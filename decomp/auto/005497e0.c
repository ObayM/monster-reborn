#include "../decomp.h"

/* frees everything through the virtual destructor, then sets the count, allocates the loaded, priority
 * and age arrays and clears the loaded flags */
GAME_FN(0x5497e0, THISCALL, void, AssetList_SetCount, (uint32_t *self, int32_t count)) {
    CALL_THIS(((uint32_t *)*self)[0x48 / 4], self);
    CALL(AssetList_FreeArrays, self);
    self[1] = (uint32_t)count;
    if (count != 0) {
        CALL(ByteArray_Alloc, (uint8_t *)self + 0xc, count);
        CALL(AutoArray_Allocate, (uint8_t *)self + 0x18, count);
        CALL(AutoArray_Allocate, (uint8_t *)self + 0x24, count);
        CALL_THIS(((uint32_t *)*self)[0x44 / 4], self);
        for (int32_t i = 0; i < count; i++) {
            FIELD(uint8_t, FIELD(uint8_t *, self, 0x10), i) = 0;
        }
    }
}
