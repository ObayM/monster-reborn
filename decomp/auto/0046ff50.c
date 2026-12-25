#include "../types/label.h"

/* looks up the entry for an index, clears it, and stores the result into fields 0x90/0x94/0x98 of this */
GAME_FN(0x46ff50, THISCALL, uint32_t, Label_SetPicture, (Label *self, int32_t idx, int32_t flag)) {
    uint8_t *pictures = (uint8_t *)Label_Pictures;
    int32_t slot = idx;
    int32_t width, height;
    uint8_t *surface;

    uint8_t *lookup = FIELD(uint8_t *, pictures, 0x50);
    CALL_THIS(FIELD(uint32_t *, lookup, 0)[0], lookup, &slot);
    CALL_THIS(FIELD(uint32_t *, pictures, 0)[2], pictures, slot, 0xffffffff);
    FIELD(uint32_t, FIELD(uint8_t *, pictures, 0x28), slot * 4) = 0;

    surface = FIELD(uint8_t *, FIELD(uint8_t *, pictures, 0x60), slot * 8 + 4);
    VCALL(surface, SURFACE_GET_SIZE, &width, &height);

    if (flag != 0) {
        FIELD(int32_t, self, 0x90) = flag;
        FIELD(int32_t, self, 0x94) = height;
        FIELD(int32_t, self, 0x98) = idx;
        return (uint32_t)height;
    }
    FIELD(int32_t, self, 0x98) = idx;
    FIELD(int32_t, self, 0x90) = width / 11;
    FIELD(int32_t, self, 0x94) = height;
    return (uint32_t)width * 0x2e8ba2e9;
}
