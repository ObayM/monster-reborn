#include "../decomp.h"

typedef struct Data48 Data48;
typedef struct Node Node;

struct Data48 {
    uint32_t unknown00[2];  /* 0x00 */
    uint32_t compare[4];    /* 0x08 */
    uint32_t unknown18[4];  /* 0x18 */
    uint32_t field28;       /* 0x28 */
    uint32_t field2c;       /* 0x2c */
    uint32_t field30;       /* 0x30 */
    uint32_t padding[5];    /* 0x34 */
};
_Static_assert(sizeof(Data48) == 0x48 &&
               offsetof(Data48, compare) == 0x08 &&
               offsetof(Data48, field28) == 0x28 &&
               offsetof(Data48, field2c) == 0x2c &&
               offsetof(Data48, field30) == 0x30, "Data48");

struct Node {
    Data48 *data;           /* 0x00 */
    uint32_t obj1;          /* 0x04 */
    uint32_t obj2;          /* 0x08 */
    uint32_t timestamp;     /* 0x0c */
    uint32_t active;        /* 0x10 */
    uint32_t id;            /* 0x14 */
    Node *next;             /* 0x18 */
};
_Static_assert(sizeof(Node) == 0x1c &&
               offsetof(Node, data) == 0x00 &&
               offsetof(Node, obj1) == 0x04 &&
               offsetof(Node, obj2) == 0x08 &&
               offsetof(Node, timestamp) == 0x0c &&
               offsetof(Node, active) == 0x10 &&
               offsetof(Node, id) == 0x14 &&
               offsetof(Node, next) == 0x18, "Node");

typedef struct Param2 Param2;
struct Param2 {
    uint32_t unknown0;      /* 0x00 */
    uint32_t obj1;          /* 0x04 */
    uint32_t obj2;          /* 0x08 */
    Data48 *data;           /* 0x0c */
};
_Static_assert(offsetof(Param2, obj1) == 0x04 &&
               offsetof(Param2, obj2) == 0x08 &&
               offsetof(Param2, data) == 0x0c, "Param2");

typedef struct ThisObj ThisObj;
struct ThisObj {
    uint32_t unknown[2];    /* 0x00 */
    uint8_t critical[0x18]; /* 0x08 */
    uint8_t gap[0x234];     /* 0x20 */
    Node sentinel;          /* 0x254 */
    uint32_t flag270;       /* 0x270 */
};
_Static_assert(offsetof(ThisObj, critical) == 0x08 &&
               offsetof(ThisObj, sentinel) == 0x254 &&
               offsetof(ThisObj, flag270) == 0x270, "ThisObj");

/* looks up or creates a cached entry matching the source data and refreshes its clones */
GAME_FN(0x401770, THISCALL, uint32_t, sub_401770, (ThisObj *self, Param2 *param2)) {
    Data48 *d;
    Data48 *cmpData;
    Data48 *copySrc;
    Data48 *sd;
    Node *sentinel;
    Node *head;
    Node *node;
    Node *next;
    Node *nn;
    uint32_t critAddr;
    uint32_t i;
    uint32_t obj;
    uint32_t vtbl;
    uint32_t fn;
    uint32_t len;
    uint32_t allocSize;
    uint32_t newStr;
    uint32_t srcStr;
    uint32_t destStr;
    uint32_t t;
    uint32_t *dst;
    uint32_t *src;
    int matched;
    int foundInactive;

    d = param2->data;
    if (d->field2c >= d->field28) {
        return 0;
    }

    critAddr = (uint32_t)(uintptr_t)&self->critical;
    CALL_STD(GAME_VAR(uint32_t, 0x5da1fc), critAddr);

    sentinel = &self->sentinel;
    head = sentinel->next;
    cmpData = param2->data;

    node = head;
    matched = 0;
    if (node != sentinel) {
        for (;;) {
            d = node->data;
            if (cmpData->compare[0] == d->compare[0] &&
                cmpData->compare[1] == d->compare[1] &&
                cmpData->compare[2] == d->compare[2] &&
                cmpData->compare[3] == d->compare[3]) {
                matched = 1;
                break;
            }
            node = node->next;
            if (node == sentinel) {
                break;
            }
        }
    }

    if (!matched) {
        node = head;
        self->flag270 = 1;
        foundInactive = 0;

        if (node != sentinel) {
            while (node->active != 0) {
                node = node->next;
                if (node == sentinel) {
                    break;
                }
            }
            if (node != sentinel) {
                i = GAME_VAR(uint32_t, 0x5eb420) + 1;
                GAME_VAR(uint32_t, 0x5eb420) = i;
                node->id = i;
                foundInactive = 1;
            }
        }

        if (!foundInactive) {
            node = head;
            next = node->next;
            while (next != sentinel) {
                node = next;
                next = node->next;
            }

            nn = (Node *)(uintptr_t)CALL_CDECL(0x54a1d0, 0x1c);
            if (nn != NULL) {
                for (i = 0; i < 7; i++) {
                    ((uint32_t *)nn)[i] = 0;
                }
                i = GAME_VAR(uint32_t, 0x5eb420) + 1;
                GAME_VAR(uint32_t, 0x5eb420) = i;
                nn->id = i;
                node->next = nn;
                node = nn;
                nn->next = sentinel;
            } else {
                node->next = NULL;
                *(volatile uint32_t *)0x18 = (uint32_t)(uintptr_t)sentinel;
                return 0;
            }
        }
    }

    if (node->data != NULL) {
        if (node->data->field30 != 0) {
            CALL_CDECL(0x54a2d0, node->data->field30);
            node->data->field30 = 0;
        }
        if (node->data != NULL) {
            CALL_CDECL(0x54a2d0, (uint32_t)(uintptr_t)node->data);
            node->data = NULL;
        }
    }

    obj = node->obj1;
    if (obj != 0) {
        vtbl = *(uint32_t *)(uintptr_t)obj;
        fn = *(uint32_t *)(uintptr_t)(vtbl + 8);
        CALL_STD(fn, obj);
        node->obj1 = 0;
    }

    obj = node->obj2;
    if (obj != 0) {
        vtbl = *(uint32_t *)(uintptr_t)obj;
        fn = *(uint32_t *)(uintptr_t)(vtbl + 8);
        CALL_STD(fn, obj);
        node->obj2 = 0;
    }

    obj = param2->obj1;
    vtbl = *(uint32_t *)(uintptr_t)obj;
    fn = *(uint32_t *)(uintptr_t)(vtbl + 0x14);
    CALL_STD(fn, obj, (uint32_t)(uintptr_t)&node->obj1);

    obj = param2->obj2;
    vtbl = *(uint32_t *)(uintptr_t)obj;
    fn = *(uint32_t *)(uintptr_t)(vtbl + 0x14);
    CALL_STD(fn, obj, (uint32_t)(uintptr_t)&node->obj2);

    node->data = (Data48 *)(uintptr_t)CALL_CDECL(0x54a1d0, 0x48);
    copySrc = param2->data;
    dst = (uint32_t *)(uintptr_t)node->data;
    src = (uint32_t *)(uintptr_t)copySrc;
    for (i = 0; i < 0x12; i++) {
        dst[i] = src[i];
    }

    sd = param2->data;
    if (sd->field30 != 0) {
        len = CALL_CDECL(0x5c360e, sd->field30);
        allocSize = len * 2 + 2;
        newStr = CALL_CDECL(0x54a1d0, allocSize);
        node->data->field30 = newStr;

        sd = param2->data;
        srcStr = sd->field30;
        destStr = node->data->field30;
        CALL_CDECL(0x5c36da, destStr, srcStr);
    }

    t = CALL_STD(GAME_VAR(uint32_t, 0x5da330));
    node->timestamp = t;
    node->active = 1;
    CALL_STD(GAME_VAR(uint32_t, 0x5da1f8), critAddr);

    return 0;
}
