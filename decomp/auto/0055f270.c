#include "../decomp.h"

#define NIL_A3708 Sound_SetNil
#define W(a, i) (((uint32_t *)(a))[i])

static void RbRotL_55f270(uint32_t head, uint32_t x) {
    uint32_t lk, y;
    CALL(CritSec_Enter, &lk);
    y = W(x, 2);
    W(x, 2) = W(y, 0);
    if (W(y, 0) != NIL_A3708) W(W(y, 0), 1) = x;
    W(y, 1) = W(x, 1);
    if (x == W(head, 1)) {
        W(head, 1) = y;
    } else {
        uint32_t p = W(x, 1);
        if (x == W(p, 0)) W(p, 0) = y; else W(p, 2) = y;
    }
    W(y, 0) = x;
    W(x, 1) = y;
    CALL_THIS(AT_CritSec_Leave, &lk);
}

static void RbRotR_55f270(uint32_t head, uint32_t x) {
    uint32_t lk, y;
    CALL(CritSec_Enter, &lk);
    y = W(x, 0);
    W(x, 0) = W(y, 2);
    if (W(y, 2) != NIL_A3708) W(W(y, 2), 1) = x;
    W(y, 1) = W(x, 1);
    if (x == W(head, 1)) {
        W(head, 1) = y;
    } else {
        uint32_t p = W(x, 1);
        if (x == W(p, 2)) W(p, 2) = y; else W(p, 0) = y;
    }
    W(y, 2) = x;
    W(x, 1) = y;
    CALL_THIS(AT_CritSec_Leave, &lk);
}

/* std::map (red-black tree) erase(iterator): returns the iterator following the erased node via ret */
GAME_FN(0x55f270, THISCALL, uint32_t *, SoundSet_EraseNode, (uint32_t this_, uint32_t *ret, uint32_t node)) {
    uint32_t lk0, lk1;
    uint32_t x = node, edi, esi, eax, head, s;

    CALL(SoundSetIterator_Increment, &node);
    CALL(CritSec_Enter, &lk0);
    edi = W(x, 0);
    if (edi == NIL_A3708) {
        edi = W(x, 2);
        goto repl;
    }
    esi = W(x, 2);
    if (esi == NIL_A3708) goto repl;

    CALL(CritSec_Enter, &lk1);
    eax = W(esi, 0);
    while (eax != NIL_A3708) {
        esi = eax;
        eax = W(esi, 0);
    }
    CALL_THIS(AT_CritSec_Leave, &lk1);
    edi = W(esi, 2);
    if (esi == x) goto repl;

    W(W(x, 0), 1) = esi;
    W(esi, 0) = W(x, 0);
    if (esi == W(x, 2)) {
        W(edi, 1) = esi;
    } else {
        W(edi, 1) = W(esi, 1);
        W(W(esi, 1), 0) = edi;
        W(esi, 2) = W(x, 2);
        W(W(x, 2), 1) = esi;
    }
    head = W(this_, 1);
    if (W(head, 1) == x) {
        W(head, 1) = esi;
    } else {
        eax = W(x, 1);
        if (W(eax, 0) == x) W(eax, 0) = esi; else W(eax, 2) = esi;
    }
    W(esi, 1) = W(x, 1);
    {
        uint32_t t = W(esi, 4);
        W(esi, 4) = W(x, 4);
        W(x, 4) = t;
    }
    goto fix;

repl:
    W(edi, 1) = W(x, 1);
    head = W(this_, 1);
    if (W(head, 1) == x) {
        W(head, 1) = edi;
    } else {
        eax = W(x, 1);
        if (W(eax, 0) == x) W(eax, 0) = edi; else W(eax, 2) = edi;
    }
    head = W(this_, 1);
    if (W(head, 0) == x) {
        if (W(x, 2) == NIL_A3708) {
            W(head, 0) = W(x, 1);
        } else {
            esi = edi;
            CALL(CritSec_Enter, &lk1);
            eax = W(edi, 0);
            while (eax != NIL_A3708) {
                esi = eax;
                eax = W(esi, 0);
            }
            CALL_THIS(AT_CritSec_Leave, &lk1);
            W(W(this_, 1), 0) = esi;
        }
    }
    head = W(this_, 1);
    if (W(head, 2) == x) {
        if (W(x, 0) == NIL_A3708) {
            W(head, 2) = W(x, 1);
        } else {
            esi = edi;
            CALL(CritSec_Enter, &lk1);
            eax = W(edi, 2);
            while (eax != NIL_A3708) {
                esi = eax;
                eax = W(esi, 2);
            }
            CALL_THIS(AT_CritSec_Leave, &lk1);
            W(W(this_, 1), 2) = esi;
        }
    }

fix:
    if (W(x, 4) == 1) {
        for (;;) {
            uint32_t p;
            head = W(this_, 1);
            if (edi == W(head, 1)) break;
            if (W(edi, 4) != 1) break;
            p = W(edi, 1);
            if (edi == W(p, 0)) {
                s = W(p, 2);
                if (W(s, 4) == 0) {
                    W(s, 4) = 1;
                    W(W(edi, 1), 4) = 0;
                    RbRotL_55f270(head, W(edi, 1));
                    s = W(W(edi, 1), 2);
                }
                if (W(W(s, 0), 4) == 1 && W(W(s, 2), 4) == 1) {
                    W(s, 4) = 0;
                    edi = W(edi, 1);
                    continue;
                }
                if (W(W(s, 2), 4) == 1) {
                    W(W(s, 0), 4) = 1;
                    W(s, 4) = 0;
                    RbRotR_55f270(head, s);
                    s = W(W(edi, 1), 2);
                }
                W(s, 4) = W(W(edi, 1), 4);
                W(W(edi, 1), 4) = 1;
                W(W(s, 2), 4) = 1;
                RbRotL_55f270(head, W(edi, 1));
                break;
            } else {
                s = W(p, 0);
                if (W(s, 4) == 0) {
                    W(s, 4) = 1;
                    W(W(edi, 1), 4) = 0;
                    RbRotR_55f270(head, W(edi, 1));
                    s = W(W(edi, 1), 0);
                }
                if (W(W(s, 2), 4) == 1 && W(W(s, 0), 4) == 1) {
                    W(s, 4) = 0;
                    edi = W(edi, 1);
                    continue;
                }
                if (W(W(s, 0), 4) == 1) {
                    W(W(s, 2), 4) = 1;
                    W(s, 4) = 0;
                    RbRotL_55f270(head, s);
                    s = W(W(edi, 1), 0);
                }
                W(s, 4) = W(W(edi, 1), 4);
                W(W(edi, 1), 4) = 1;
                W(W(s, 0), 4) = 1;
                RbRotR_55f270(head, W(edi, 1));
                break;
            }
        }
        W(edi, 4) = 1;
    }
    CALL(Mem_Free, x);
    W(this_, 3) = W(this_, 3) - 1;
    *ret = node;
    CALL_THIS(AT_CritSec_Leave, &lk0);
    return ret;
}
