#include "../decomp.h"

typedef struct TmpList TmpList;
struct TmpList {
    uint32_t vtbl;      /* 0x00 */
    uint32_t *node;     /* 0x04 */
    TmpList *next;      /* 0x08 */
    TmpList *prev;      /* 0x0c */
};
_Static_assert(offsetof(TmpList, node) == 4 && offsetof(TmpList, next) == 8 && offsetof(TmpList, prev) == 0xc, "TmpList");

/* builds two single-node temp lists holding (a,b,-1) and passes them to calls on two sub-objects of this */
GAME_FN(0x464e20, THISCALL, void, sub_464e20, (uint8_t *self, int32_t idx, uint32_t a, uint32_t b)) {
    TmpList l1, l2;
    uint32_t *n;
    uint8_t *obj;

    n = (uint32_t *)CALL_CDECL(0x54a1d0, 0xc);
    if (n) {
        n[0] = a;
        n[1] = b;
        n[2] = 0xffffffff;
    }
    obj = self + (idx + 0xb) * 0x10;
    l1.node = NULL;
    l1.prev = NULL;
    l1.next = NULL;
    l1.vtbl = 0x5db830;
    CALL_THIS(GAME_VAR(uint32_t, 0x5db834), &l1);
    if (n) {
        l1.node = n;
        l1.prev = &l1;
        l1.next = &l1;
    }
    CALL_THIS(0x477fa0, obj, FIELD(uint32_t, obj, 8), &l1);
    l1.vtbl = 0x5db830;
    CALL_THIS(0x54db00, &l1);

    n = (uint32_t *)CALL_CDECL(0x54a1d0, 0xc);
    if (n) {
        n[0] = a;
        n[1] = b;
        n[2] = 0xffffffff;
    }
    obj = self + (idx + 7) * 0x10;
    l2.node = NULL;
    l2.prev = NULL;
    l2.next = NULL;
    l2.vtbl = 0x5db830;
    CALL_THIS(GAME_VAR(uint32_t, 0x5db834), &l2);
    if (n) {
        l2.node = n;
        l2.prev = &l2;
        l2.next = &l2;
    }
    CALL_THIS(0x478670, obj, FIELD(uint32_t, obj, 8), 1, &l2);
    l2.vtbl = 0x5db830;
    if (l2.next) {
        if (l2.next == &l2) {
            CALL_CDECL(0x54a2d0, l2.node);
            return;
        }
        l2.next->prev = l2.prev;
        l2.prev->next = l2.next;
    }
}
