#include "../decomp.h"

/* increments every element of the array at self+0x28 */
GAME_FN(0x549cd0, THISCALL, uint32_t, AssetList_Age, (uint8_t *self)) {
    int32_t count = FIELD(int32_t, self, 0x4);
    uint32_t i = 0;
    if (count > 0) {
        do {
            int32_t *arr = (int32_t *)FIELD(uint32_t, self, 0x28);
            arr[i] = arr[i] + 1;
            i++;
            count = FIELD(int32_t, self, 0x4);
        } while ((int32_t)i < count);
    }
    return i;
}
