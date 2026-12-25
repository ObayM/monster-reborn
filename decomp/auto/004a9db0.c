#include "../decomp.h"

/* destructor: sets vtable, clears the container at 0x5f6d78 over the range from the iterator, releases the refcounted buffer at +0x48, resets vtable */
GAME_FN(0x4a9db0, THISCALL, void, sub_4a9db0, (uint32_t *self)) {
    uint32_t it[3];
    uint32_t out14;
    uint32_t out10;
    uint32_t endv;
    uint32_t cur;
    uint32_t buf;

    self[0] = 0x5dc6ec;
    it[0] = (uint32_t)(uintptr_t)self;
    it[2] = (uint32_t)(uintptr_t)self;
    endv = CALL(Map_UpperBound_4ad090, 0x5f6d78, &it[0]);
    cur = *(uint32_t *)(uintptr_t)CALL(sub_4acf60, 0x5f6d78, &out14, &it[0]);
    it[1] = cur;
    while (it[1] != endv) {
        CALL(TreeIter_Next_4ac600, &it[1]);
    }
    CALL(Tree_EraseRange_4ac4d0, 0x5f6d78, &out10, cur, endv);
    CALL(sub_4a9e80, self);
    buf = self[0x12];
    if (buf != 0) {
        uint8_t c = *(uint8_t *)(uintptr_t)(buf - 1);
        if (c == 0 || c == 0xff) {
            CALL(sub_54a2d0, buf - 1);
        } else {
            *(uint8_t *)(uintptr_t)(buf - 1) = (uint8_t)(c - 1);
        }
    }
    self[0x12] = 0;
    self[0x13] = 0;
    self[0x14] = 0;
    self[0] = STR(0x5dc534, "`iI");
}
