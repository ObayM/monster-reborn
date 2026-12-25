/* Timers, Windows timer resolution, the list of all timers */
#include "../pixels.h"

GAME_FN(0x565140, CDECLCALL, uint32_t, TimerCaps_StaticInit, (void)) {
    return CALL(TimerCaps_Init, ADDR(Timer_CapsInfo));
}

GAME_FN(0x565160, CDECLCALL, uint32_t, TimerCaps_StaticInit2, (void)) {
    guest_shift(4);   /* a jmp */
    return CALL(TimerCaps_Init, ADDR(Timer_Caps));
}

/* finds the shortest timer period with timeGetDevCaps; if that fails or is 10 ms or more, notes 1 ms and that it isn't usable */
GAME_FN(0x565170, THISCALL, uint32_t, TimerCaps_Init, (uint32_t self)) {
    int ok = WIN32(timeGetDevCaps, ADDR(Timer_MinPeriod), 8) == 0 && Timer_MinPeriod < 10;
    if (!ok) Timer_MinPeriod = 1;
    Timer_UsesWinmm = ok;
    return self;
}

/* timer resolution init: queries timeGetDevCaps, refcounts and calls timeBeginPeriod */
GAME_FN(0x5651b0, CDECLCALL, uint32_t, Timer_Init, (void)) {
    if (WIN32(timeGetDevCaps, ADDR(Timer_MinPeriod), 8) != 0) {
        Timer_UsesWinmm = 0;
        Timer_MinPeriod = 1;
        return 1;
    }
    uint32_t period = Timer_MinPeriod;
    int usable = period < 10;
    if (!usable) {
        period = 1;
        Timer_MinPeriod = 1;
    }
    uint32_t count = GAME_VAR(uint32_t, ADDR(Timer_Count));
    Timer_UsesWinmm = usable;
    GAME_VAR(uint32_t, ADDR(Timer_Count)) = count + 1;
    if (count == 0 && usable) {
        WIN32(timeBeginPeriod, period);
        period = Timer_MinPeriod;
    }
    return period;
}

/* decrement timer period refcount; call timeEndPeriod when it reaches zero and a period was set */
GAME_FN(0x565220, CDECLCALL, void, Timer_EndPeriod, (void)) {
    Timer_Count = Timer_Count - 1;
    if (Timer_Count == 0 && Timer_UsesWinmm != 0) {
        WIN32(timeEndPeriod, Timer_MinPeriod);
    }
}

GAME_FN(0x565250, CDECLCALL, uint32_t, TimerList_StaticInit, (void)) {
    CALL(TimerList_Construct);
    return CALL(TimerList_DestroyAtExit);
}

GAME_FN(0x565260, CDECLCALL, uint32_t, TimerList_Construct, (void)) {
    return CALL(TimerSet_Init, (void *)ADDR(Timer_Set), &ORIG_STACK(uint8_t, 3), &ORIG_STACK(uint8_t, 2));
}

GAME_FN(0x565280, CDECLCALL, uint32_t, TimerList_DestroyAtExit, (void)) {
    return CALL(Exit_Register, (void *)AT_TimerList_Destroy);
}

GAME_FN(0x565290, CDECLCALL, void, TimerList_Destroy, (void)) {
    if (TimerList_IsGone & 1) return;
    TimerList_IsGone |= 1;

    uint32_t critsec = ADDR(Timer_Set), *slot = &critsec;

    uint32_t head = Timer_SetHead;
    CALL(TimerSet_EraseRange, ADDR(Timer_Set), (uint32_t)slot, *(uint32_t *)head, head);

    CALL(Mem_Free, Timer_SetHead);
    Timer_SetHead = 0;
    Timer_SetCount = 0;

    CALL(CritSec_Enter, (uint32_t)slot);

    uint32_t refs = TimerSet_NilRefs - 1;
    TimerSet_NilRefs = refs;
    if (refs == 0) {
        CALL(Mem_Free, TimerSet_Nil);
        TimerSet_Nil = 0;
    }

    CALL_THIS(AT_CritSec_Leave, (uint32_t)slot);
}

GAME_FN(0x565320, THISCALL, uint32_t, Timer_Construct, (uint32_t *self)) {
    uint32_t out[2];
    uint32_t key = (uint32_t)self;
    self[0] = ADDR(Timer_Vtable);
    CALL(TimerSet_Insert, ADDR(Timer_Set), out, &key);
    CALL(Timer_Reset, self);
    return (uint32_t)self;
}

GAME_DELETE(0x565360, Timer_Delete, Timer_Destroy)

GAME_FN(0x565380, THISCALL, uint32_t, Timer_Destroy, (uint32_t *self)) {
    volatile uint32_t *key_slot = (volatile uint32_t *)((uint8_t *)guest_frame() + 0x8);
    volatile uint32_t *iter_slot = (volatile uint32_t *)((uint8_t *)guest_frame() + 0xc);
    volatile uint32_t *out_slot = (volatile uint32_t *)((uint8_t *)guest_frame() + 0x10);

    *(volatile uint32_t *)self = ADDR(Timer_Vtable);
    *key_slot = (uint32_t)self;

    uint32_t last = CALL(TimerSet_UpperBound, ADDR(Timer_Set), (uint32_t)key_slot);
    uint32_t first = CALL(TimerSet_LowerBound, ADDR(Timer_Set), (uint32_t)key_slot);

    *iter_slot = first;
    while (*iter_slot != last) {
        CALL(TimerSet_Next, (uint32_t)iter_slot);
    }

    return CALL(TimerSet_EraseRange, ADDR(Timer_Set), (uint32_t)out_slot, first, last);
}

/* elapsed time of a timer: stored delta if running count > 0, else current tick minus start */
GAME_FN(0x5653e0, THISCALL, int32_t, Timer_GetElapsed, (uint8_t *self)) {
    if (FIELD(int32_t, self, 0xc) > 0)
        return FIELD(int32_t, self, 8) - FIELD(int32_t, self, 4);

    uint32_t now;
    if (Timer_UsesWinmm != 0)
        now = WIN32(timeGetTime);
    else
        now = WIN32(GetTickCount);
    return (int32_t)(now - FIELD(uint32_t, self, 4));
}

/* restarts the timer from the current system time */
GAME_FN(0x565420, THISCALL, void, Timer_Reset, (void *self)) {
    if (Timer_UsesWinmm) FIELD(uint32_t, self, 4) = WIN32(timeGetTime);
    else FIELD(uint32_t, self, 4) = WIN32(GetTickCount);
    FIELD(uint32_t, self, 0xc) = 0;
}

/* Prepares a timer set: copies two flag bytes, then under the global critical section creates
 * the shared Nil sentinel (once) and an empty root node whose children point at itself. */
GAME_FN(0x565450, THISCALL, uint8_t *, TimerSet_Init, (uint8_t *self, uint8_t *a, uint8_t *b)) {
    uint32_t guard[2];
    uint32_t *nil;
    uint32_t *parent;
    uint32_t *node;

    guard[0] = 0;
    FIELD(uint8_t, self, 0) = *b;
    FIELD(uint8_t, self, 1) = *a;
    FIELD(uint8_t, self, 8) = 0;
    CALL(CritSec_Enter, guard);
    if (TimerSet_Nil == NULL) {
        nil = (uint32_t *)CALL(Mem_Alloc, 0x14);
        nil[1] = 0;
        nil[4] = 1;
        TimerSet_Nil = (uint32_t)nil;
        nil[0] = 0;
        ((uint32_t *)TimerSet_Nil)[2] = 0;
    }
    TimerSet_NilRefs++;
    parent = (uint32_t *)TimerSet_Nil;
    node = (uint32_t *)CALL(Mem_Alloc, 0x14);
    node[1] = (uint32_t)parent;
    node[4] = 0;
    FIELD(uint32_t *, self, 4) = node;
    FIELD(uint32_t, self, 0xc) = 0;
    node[0] = (uint32_t)node;
    FIELD(uint32_t *, self, 4)[2] = (uint32_t)FIELD(uint32_t *, self, 4);
    CALL_THIS(AT_CritSec_Leave, guard);
    return self;
}

GAME_FN(0x565520, THISCALL, void, TimerSet_Insert, (uint32_t *self, uint32_t *out, uint32_t *key)) {
    uint32_t lock;
    uint32_t local4 = 0;
    uint32_t *p3 = key;
    uint32_t *head = (uint32_t *)self[1];
    uint32_t *esi = (uint32_t *)head[1];
    uint32_t *edi;
    uint32_t *it;
    uint32_t *nil;
    uint32_t bl = 1;
    uint32_t *r;

    CALL(CritSec_Enter, &lock);
    nil = GAME_VAR(uint32_t *, ADDR(TimerSet_Nil));
    edi = head;
    if (esi != nil) {
        do {
            edi = esi;
            bl = (*p3 < edi[3]) ? 1 : 0;
            if (bl) esi = (uint32_t *)edi[0];
            else esi = (uint32_t *)edi[2];
        } while (esi != nil);
    }
    CALL_THIS(AT_CritSec_Leave, &lock);

    if (*(uint8_t *)((uint8_t *)self + 8) != 0) {
        r = (uint32_t *)CALL(TimerSet_InsertNode, self, &p3, esi, edi, p3);
        local4 = (local4 & ~0xffu) | 1;
        out[0] = *r;
        out[1] = local4;
        return;
    }
    it = edi;
    if (bl) {
        if (edi == *(uint32_t **)(((uint32_t *)self[1])[0] ? (uint32_t)0 : 0) || 1) {
            if (edi == (uint32_t *)((uint32_t *)self[1])[0]) {
                r = (uint32_t *)CALL(TimerSet_InsertNode, self, &p3, esi, edi, p3);
                local4 = (local4 & ~0xffu) | 1;
                out[0] = *r;
                out[1] = local4;
                return;
            }
        }
        CALL(Previous_0x5660e0, &it);
    }
    if (it[3] < *p3) {
        r = (uint32_t *)CALL(TimerSet_InsertNode, self, &p3, esi, edi, p3);
        local4 = (local4 & ~0xffu) | 1;
        out[0] = *r;
        out[1] = local4;
        return;
    }
    local4 = local4 & ~0xffu;
    out[0] = (uint32_t)it;
    out[1] = local4;
}

/* erases the timers in [first, last); when that is the whole set, empties the tree in one pass */
GAME_FN(0x565650, THISCALL, uint32_t *, TimerSet_EraseRange, (uint32_t *self, uint32_t *out, uint32_t first, uint32_t last)) {
    uint32_t lock, erased;

    if (self[3] != 0) {
        uint32_t *head = (uint32_t *)self[1];
        if (first == head[0] && last == (uint32_t)head) {
            uint32_t *node;
            uint32_t *next;

            CALL(CritSec_Enter, &lock);
            node = (uint32_t *)((uint32_t *)self[1])[1];
            CALL(CritSec_Enter, &last);
            if (node != GAME_VAR(uint32_t *, ADDR(TimerSet_Nil))) {
                do {
                    CALL(TimerSet_FreeSubtree, self, node[2]);
                    next = (uint32_t *)node[0];
                    CALL(Mem_Free, node);
                    node = next;
                } while (node != GAME_VAR(uint32_t *, ADDR(TimerSet_Nil)));
            }
            CALL_THIS(AT_CritSec_Leave, &last);

            ((uint32_t *)self[1])[1] = TimerSet_Nil;
            head = (uint32_t *)self[1];
            self[3] = 0;
            head[0] = (uint32_t)head;
            head = (uint32_t *)self[1];
            head[2] = (uint32_t)head;
            *out = *(uint32_t *)self[1];

            CALL_THIS(AT_CritSec_Leave, &lock);
            return out;
        }
    }

    {
        uint32_t cur = first;
        while (cur != last) {
            uint32_t prev = cur;
            CALL(TimerSet_Next, &first);
            CALL(Erase_0x565780, self, &erased, prev);
            cur = first;
        }
        *out = cur;
        return out;
    }
}

/* frees a whole subtree: the child links first, then the flat list of nodes */
GAME_FN(0x565ca0, THISCALL, uint32_t, TimerSet_FreeSubtree, (void *self, uint32_t *node)) {
    uint32_t lock;
    CALL(CritSec_Enter, &lock);
    if (node != GAME_VAR(uint32_t *, ADDR(TimerSet_Nil))) {
        uint32_t *cur = node;
        do {
            CALL(TimerSet_FreeSubtree, self, cur[2]);
            uint32_t *next = (uint32_t *)cur[0];
            CALL(Mem_Free, cur);
            cur = next;
        } while (cur != GAME_VAR(uint32_t *, ADDR(TimerSet_Nil)));
    }
    return CALL_THIS(AT_CritSec_Leave, &lock);
}

/* the head's parent is the root, its left and right the smallest and biggest node */
typedef struct RbNode RbNode;

struct RbNode {
    RbNode *left;               /* 0x00 */
    RbNode *parent;             /* 0x04 */
    RbNode *right;              /* 0x08 */
    uint32_t key;               /* 0x0c */
    uint32_t color;             /* 0x10  0 red, 1 black */
};

typedef struct TimerSet {
    uint32_t unknown_00;
    RbNode *head;               /* 0x04 */
    uint32_t unknown_08;
    uint32_t count;             /* 0x0c */
} TimerSet;

#define NIL GAME_VAR(RbNode *, ADDR(TimerSet_Nil))

/* rotate x to the left, lifting its right child */
static void rotate_left(TimerSet *set, RbNode *x) {
    uint32_t guard[2];
    RbNode *head = set->head;
    CALL(CritSec_Enter, guard);
    RbNode *y = x->right;
    x->right = y->left;
    if (y->left != NIL)
        y->left->parent = x;
    y->parent = x->parent;
    if (x == head->parent)
        head->parent = y;
    else if (x == x->parent->left)
        x->parent->left = y;
    else
        x->parent->right = y;
    y->left = x;
    x->parent = y;
    CALL_THIS(AT_CritSec_Leave, guard);
}

/* rotate x to the right, lifting its left child */
static void rotate_right(TimerSet *set, RbNode *x) {
    uint32_t guard[2];
    RbNode *head = set->head;
    CALL(CritSec_Enter, guard);
    RbNode *y = x->left;
    x->left = y->right;
    if (y->right != NIL)
        y->right->parent = x;
    y->parent = x->parent;
    if (x == head->parent)
        head->parent = y;
    else if (x == x->parent->right)
        x->parent->right = y;
    else
        x->parent->left = y;
    y->right = x;
    x->parent = y;
    CALL_THIS(AT_CritSec_Leave, guard);
}

/* links a new red node under parent and rebalances the tree */
GAME_FN(0x565d30, THISCALL, uint32_t *, TimerSet_InsertNode,
        (uint32_t this_, uint32_t *out, uint32_t flag, RbNode *parent, uint32_t *key)) {
    TimerSet *set = (TimerSet *)this_;
    uint32_t guard[2];
    CALL(CritSec_Enter, guard);

    RbNode *node = (RbNode *)CALL(Mem_Alloc, sizeof(RbNode));
    node->parent = parent;
    node->color = 0;
    node->left = NIL;
    node->right = NIL;
    CALL(Vector_ConstructDword, &node->key, key);
    set->count++;

    RbNode *head = set->head;
    if (parent == head || flag != TimerSet_Nil || *key < parent->key) {
        parent->left = node;
        head = set->head;
        if (parent == head) {
            head->parent = node;
            set->head->right = node;
        } else if (parent == head->left) {
            head->left = node;
        }
    } else {
        parent->right = node;
        head = set->head;
        if (parent == head->right)
            head->right = node;
    }

    RbNode *x = node;
    while (x != set->head->parent) {
        RbNode *p = x->parent;
        if (p->color != 0)
            break;
        RbNode *grandparent = p->parent;
        if (p == grandparent->left) {
            RbNode *uncle = grandparent->right;
            if (uncle->color == 0) {
                p->color = 1;
                uncle->color = 1;
                x->parent->parent->color = 0;
                x = x->parent->parent;
            } else {
                if (x == p->right) {
                    x = p;
                    rotate_left(set, x);
                }
                x->parent->color = 1;
                x->parent->parent->color = 0;
                rotate_right(set, x->parent->parent);
            }
        } else {
            RbNode *uncle = grandparent->left;
            if (uncle->color == 0) {
                p->color = 1;
                uncle->color = 1;
                x->parent->parent->color = 0;
                x = x->parent->parent;
            } else {
                if (x == p->left) {
                    x = p;
                    rotate_right(set, x);
                }
                x->parent->color = 1;
                x->parent->parent->color = 0;
                rotate_left(set, x->parent->parent);
            }
        }
    }
    set->head->parent->color = 1;

    *out = (uint32_t)node;
    CALL_THIS(AT_CritSec_Leave, guard);
    return out;
}

/* One node of the balanced tree behind TimerSet, as far as the iterator needs it */
typedef struct TimerNode {
    uint32_t left;
    uint32_t parent;
    uint32_t right;
} TimerNode;

/* Steps the iterator in *self on to the in-order successor of the node it holds */
GAME_FN(0x566030, THISCALL, uint32_t, TimerSet_Next, (uint32_t *self)) {
    uint32_t guard1, guard2;
    uint32_t nil;
    TimerNode *node, *next, *parent;

    CALL(CritSec_Enter, &guard1);
    node = (TimerNode *)*self;
    nil = TimerSet_Nil;
    next = (TimerNode *)node->right;
    if ((uint32_t)next != nil) {
        CALL(CritSec_Enter, &guard2);
        nil = TimerSet_Nil;
        while ((uint32_t)next->left != nil) {
            next = (TimerNode *)next->left;
        }
        CALL_THIS(AT_CritSec_Leave, &guard2);
        *self = (uint32_t)next;
    } else {
        parent = (TimerNode *)node->parent;
        while (*self == (uint32_t)parent->right) {
            *self = (uint32_t)parent;
            parent = (TimerNode *)parent->parent;
        }
        if (((TimerNode *)*self)->right != (uint32_t)parent) {
            *self = (uint32_t)parent;
        }
    }
    return CALL_THIS(AT_CritSec_Leave, &guard1);
}

/* lower_bound over the timer tree: the first node whose key is not below the given one */
GAME_FN(0x5661a0, THISCALL, uint32_t *, TimerSet_LowerBound, (uint32_t *self, uint32_t *key)) {
    uint32_t guard = 0;
    CALL(CritSec_Enter, &guard);
    uint32_t *match = (uint32_t *)self[1];
    uint32_t *nil = GAME_VAR(uint32_t *, ADDR(TimerSet_Nil));
    for (uint32_t *node = (uint32_t *)match[1]; node != nil; ) {
        if (node[3] < *key) {
            node = (uint32_t *)node[2];
        } else {
            match = node;
            node = (uint32_t *)node[0];
        }
    }
    CALL_THIS(AT_CritSec_Leave, &guard);
    return match;
}
_Static_assert(offsetof(RbNode, parent) == 4 && offsetof(RbNode, right) == 8
               && offsetof(RbNode, key) == 0xc && offsetof(RbNode, color) == 0x10, "RbNode");

/* first node whose key is greater than the given one */
GAME_FN(0x5661f0, THISCALL, uint32_t *, TimerSet_UpperBound, (uint8_t *self, uint32_t *key)) {
    uint32_t guard;
    CALL(CritSec_Enter, &guard);
    RbNode *best = FIELD(RbNode *, self, 4);
    RbNode *node = best->parent;
    RbNode *nil = GAME_VAR(RbNode *, ADDR(TimerSet_Nil));
    while (node != nil) {
        if (*key < node->key) {
            best = node;
            node = node->left;
        } else {
            node = node->right;
        }
    }
    CALL_THIS(AT_CritSec_Leave, &guard);
    return (uint32_t *)best;
}

GAME_EMPTY_INIT(0x566240, Timer_StaticInit)
