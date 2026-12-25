#include "../decomp.h"

/* destructor body: unregisters this object's key from the global tree at ObjectList_Set, destroys the 16-byte elements of an embedded vector, frees its buffer and resets the vtable */
GAME_FN(0x485200, THISCALL, uint32_t, BustUpScreen_Destruct, (uint32_t *self)) {
    struct {
        uint32_t key;    /* esp+0x10 */
        int32_t count;   /* esp+0x14 */
        uint32_t self;   /* esp+0x18 */
        uint32_t sub;    /* esp+0x1c */
        uint32_t it_a;   /* esp+0x20 */
        uint32_t it_b;   /* esp+0x24 */
        uint32_t it_c;   /* esp+0x28 */
    } f;
    uint32_t *sub = self + 4;
    uint32_t *pa, *pb;
    uint32_t first, last;
    uint32_t *vec;
    uint32_t *p, *end;
    uint32_t r;

    f.self = (uint32_t)self;
    f.sub = (uint32_t)sub;
    *sub = ADDR(ObjectList_Vtable);
    f.key = (uint32_t)sub;
    pa = (uint32_t *)CALL(DwordMap_FindUpper, 0x5f3328, &f.it_a, (uint32_t)&f.key);
    pb = (uint32_t *)CALL(DwordMap_FindLower, 0x5f3328, &f.it_b, (uint32_t)&f.key);
    last = *pa;
    first = *pb;
    f.count = 0;
    CALL(DwordMap_Distance, first, last, &f.count, f.it_b);
    CALL(DwordMap_EraseRange, 0x5f3328, &f.it_c, first, last);
    if (sub == 0) {
        vec = 0;
    } else {
        vec = sub + 1;
    }
    end = (uint32_t *)vec[2];
    for (p = (uint32_t *)vec[1]; p != end; p += 4) {
        CALL_THIS(*(uint32_t *)*p, p, 0);
    }
    r = CALL(Mem_Free, vec[1]);
    vec[1] = 0;
    vec[2] = 0;
    vec[3] = 0;
    *(uint32_t *)f.self = ADDR(Screen_BaseVtable);
    return r;
}
