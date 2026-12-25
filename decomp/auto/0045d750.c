#include "../pixels.h"

/* A tree node is five words: left child, parent, right child, one not used here, color (1 black, 0 red).
 * The set's second word is the header node: its parent is the root, its left and right the two ends. */
#define NODE(n) ((uint32_t *)(n))
#define LEFT(n) (NODE(n)[0])
#define PARENT(n) (NODE(n)[1])
#define RIGHT(n) (NODE(n)[2])
#define COLOR(n) (NODE(n)[4])
#define HEAD(set) ((set)[1])
#define NIL (GAME_VAR(uint32_t, ADDR(ObjectSet_Nil)))

/* lifts x's right child into x's place */
static void RotateLeft(uint32_t *set, uint32_t *x)
{
    uint32_t lock;
    CALL(CritSec_Enter, &lock);
    uint32_t *y = NODE(RIGHT(x));
    RIGHT(x) = LEFT(y);
    if (LEFT(y) != NIL) {
        PARENT(LEFT(y)) = (uint32_t)x;
    }
    PARENT(y) = PARENT(x);

    uint32_t *head = NODE(HEAD(set));
    if ((uint32_t)x == PARENT(head)) {
        PARENT(head) = (uint32_t)y;
    } else {
        uint32_t *parent = NODE(PARENT(x));
        if ((uint32_t)x == LEFT(parent)) {
            LEFT(parent) = (uint32_t)y;
        } else {
            RIGHT(parent) = (uint32_t)y;
        }
    }
    LEFT(y) = (uint32_t)x;
    PARENT(x) = (uint32_t)y;
    CALL(CritSec_Leave);
}

/* lifts x's left child into x's place */
static void RotateRight(uint32_t *set, uint32_t *x)
{
    uint32_t lock;
    CALL(CritSec_Enter, &lock);
    uint32_t *y = NODE(LEFT(x));
    LEFT(x) = RIGHT(y);
    if (RIGHT(y) != NIL) {
        PARENT(RIGHT(y)) = (uint32_t)x;
    }
    PARENT(y) = PARENT(x);

    uint32_t *head = NODE(HEAD(set));
    if ((uint32_t)x == PARENT(head)) {
        PARENT(head) = (uint32_t)y;
    } else {
        uint32_t *parent = NODE(PARENT(x));
        if ((uint32_t)x == RIGHT(parent)) {
            RIGHT(parent) = (uint32_t)y;
        } else {
            LEFT(parent) = (uint32_t)y;
        }
    }
    RIGHT(y) = (uint32_t)x;
    PARENT(x) = (uint32_t)y;
    CALL(CritSec_Leave);
}

/* std::set erase of one node: writes the iterator to the next one into result and returns result */
GAME_FN(0x45d750, THISCALL, uint32_t *, ObjectSet_EraseNode, (uint32_t *self, uint32_t *result, uint32_t *it))
{
    uint32_t outer_lock, inner_lock;
    uint32_t *x, *y;

    uint32_t *node = it;
    CALL(ObjectSet_NextNode, &it);
    uint32_t *gone = node;
    CALL(CritSec_Enter, &outer_lock);

    x = NODE(LEFT(node));
    if (x == NODE(NIL)) {
        x = NODE(RIGHT(node));
        goto splice;
    }
    y = NODE(RIGHT(node));
    if (y == NODE(NIL)) {
        goto splice;
    }

    /* two children: the lowest node of the right side takes node's place */
    CALL(CritSec_Enter, &inner_lock);
    uint32_t next = LEFT(y);
    if (next != NIL) {
        do {
            y = NODE(next);
            next = LEFT(y);
        } while (next != NIL);
    }
    CALL(CritSec_Leave);
    x = NODE(RIGHT(y));
    gone = y;
    if (y == node) {
        goto splice;
    }
    PARENT(LEFT(node)) = (uint32_t)y;
    LEFT(y) = LEFT(node);
    if (y == NODE(RIGHT(node))) {
        PARENT(x) = (uint32_t)y;
    } else {
        PARENT(x) = PARENT(y);
        LEFT(PARENT(y)) = (uint32_t)x;
        RIGHT(y) = RIGHT(node);
        PARENT(RIGHT(node)) = (uint32_t)y;
    }
    uint32_t *head = NODE(HEAD(self));
    if (PARENT(head) == (uint32_t)node) {
        PARENT(head) = (uint32_t)y;
    } else {
        uint32_t *parent = NODE(PARENT(node));
        if (LEFT(parent) == (uint32_t)node) {
            LEFT(parent) = (uint32_t)y;
        } else {
            RIGHT(parent) = (uint32_t)y;
        }
    }
    gone = node;
    PARENT(y) = PARENT(node);
    uint32_t color = COLOR(node);
    uint32_t other = COLOR(y);
    COLOR(y) = color;
    COLOR(node) = other;
    goto rebalance;

splice:
    /* x takes node's place */
    PARENT(x) = PARENT(gone);
    head = NODE(HEAD(self));
    if (PARENT(head) == (uint32_t)node) {
        PARENT(head) = (uint32_t)x;
    } else {
        uint32_t *parent = NODE(PARENT(node));
        if (LEFT(parent) == (uint32_t)node) {
            LEFT(parent) = (uint32_t)x;
        } else {
            RIGHT(parent) = (uint32_t)x;
        }
    }
    head = NODE(HEAD(self));
    if (LEFT(head) == (uint32_t)node) {
        if (RIGHT(node) == NIL) {
            LEFT(head) = PARENT(node);
        } else {
            y = x;
            CALL(CritSec_Enter, &inner_lock);
            uint32_t next = LEFT(y);
            if (next != NIL) {
                do {
                    y = NODE(next);
                    next = LEFT(y);
                } while (next != NIL);
            }
            CALL(CritSec_Leave);
            LEFT(HEAD(self)) = (uint32_t)y;
        }
    }
    head = NODE(HEAD(self));
    if (RIGHT(head) == (uint32_t)node) {
        if (LEFT(node) == NIL) {
            RIGHT(head) = PARENT(node);
        } else {
            y = x;
            CALL(CritSec_Enter, &inner_lock);
            uint32_t next = RIGHT(y);
            if (next != NIL) {
                do {
                    y = NODE(next);
                    next = RIGHT(y);
                } while (next != NIL);
            }
            CALL(CritSec_Leave);
            RIGHT(HEAD(self)) = (uint32_t)y;
        }
    }

rebalance:
    if (COLOR(gone) == 1) {
        head = NODE(HEAD(self));
        if (x != NODE(PARENT(head))) {
            while (COLOR(x) == 1) {
                uint32_t *parent = NODE(PARENT(x));
                if (x == NODE(LEFT(parent))) {
                    y = NODE(RIGHT(parent));
                    if (COLOR(y) == 0) {
                        COLOR(y) = 1;
                        COLOR(PARENT(x)) = 0;
                        RotateLeft(self, NODE(PARENT(x)));
                        y = NODE(RIGHT(PARENT(x)));
                    }
                    if (COLOR(LEFT(y)) != 1 || COLOR(RIGHT(y)) != 1) {
                        if (COLOR(RIGHT(y)) == 1) {
                            COLOR(LEFT(y)) = 1;
                            COLOR(y) = 0;
                            RotateRight(self, y);
                            y = NODE(RIGHT(PARENT(x)));
                        }
                        COLOR(y) = COLOR(PARENT(x));
                        COLOR(PARENT(x)) = 1;
                        COLOR(RIGHT(y)) = 1;
                        RotateLeft(self, NODE(PARENT(x)));
                        break;
                    }
                } else {
                    y = NODE(LEFT(parent));
                    if (COLOR(y) == 0) {
                        COLOR(y) = 1;
                        COLOR(PARENT(x)) = 0;
                        RotateRight(self, NODE(PARENT(x)));
                        y = NODE(LEFT(PARENT(x)));
                    }
                    if (COLOR(RIGHT(y)) != 1 || COLOR(LEFT(y)) != 1) {
                        if (COLOR(LEFT(y)) == 1) {
                            COLOR(RIGHT(y)) = 1;
                            COLOR(y) = 0;
                            RotateLeft(self, y);
                            y = NODE(LEFT(PARENT(x)));
                        }
                        COLOR(y) = COLOR(PARENT(x));
                        COLOR(PARENT(x)) = 1;
                        COLOR(LEFT(y)) = 1;
                        RotateRight(self, NODE(PARENT(x)));
                        break;
                    }
                }
                COLOR(y) = 0;
                x = NODE(PARENT(x));
                if (x == NODE(PARENT(HEAD(self)))) {
                    break;
                }
            }
        }
        COLOR(x) = 1;
    }
    CALL(Mem_Free, gone);
    self[3] -= 1;
    *result = (uint32_t)it;
    CALL(CritSec_Leave);
    return result;
}
