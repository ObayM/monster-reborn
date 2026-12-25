#include "../decomp.h"

/* Moves the real mouse pointer smoothly to a spot. */
GAME_FN(0x47fcb0, THISCALL, void, PointerGlide_Start, (uint32_t self, uint32_t arg1, uint32_t arg2)) {
    uint32_t a, b;
    uint32_t obj;
    if (FIELD(uint8_t, (uint32_t)Game_Instance, 0x1068) != 0) {
        obj = (uint32_t)Mouse_Object;
        CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, obj, 0), 4), obj, &a, &b);
        FIELD(uint32_t, self, 0x44) = arg1 - a;
        FIELD(uint32_t, self, 0x50) = b;
        FIELD(uint32_t, self, 0x48) = arg2 - b;
        FIELD(uint32_t, self, 0x4c) = a;
        CALL(Tween_Start, self + 0x54, 0, 0x80, 6);
        FIELD(uint8_t, self, 0x40) = 1;
    }
}
