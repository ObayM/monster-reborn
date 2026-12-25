#include "../decomp.h"

typedef struct State_45e3d0 State_45e3d0;
struct State_45e3d0 {
    uint8_t pad00[0x10]; /* 0x00 */
    int32_t f10;         /* 0x10 */
    int32_t f14;         /* 0x14 */
    uint16_t f18;        /* 0x18 */
};
_Static_assert(offsetof(State_45e3d0, f10) == 0x10 &&
               offsetof(State_45e3d0, f14) == 0x14 &&
               offsetof(State_45e3d0, f18) == 0x18, "State_45e3d0");

/* per-frame input/state update: advances a counter, samples a field, and validates it against device state */
GAME_FN(0x45e3d0, THISCALL, uint32_t, sub_45e3d0, (State_45e3d0 *self)) {
    int32_t old14 = self->f14;
    self->f14 = (int32_t)((uint32_t)old14 + (old14 < 0x100 ? 4u : 0u));

    uint32_t src = GAME_VAR(uint32_t, Cursor_CardObject);
    if (src == 0 || GAME_VAR(uint8_t, 0x5f2fe0) != 0) {
        self->f10 = -1;
        GAME_VAR(int32_t, 0x5ebee4) = -1;
        return 0xffffffffu;
    }

    uint32_t out_ret = CALL(GetField24_418b50, src, (uint16_t *)((uint8_t *)guest_frame() + 0xa));
    uint16_t bx = *(uint16_t *)(uintptr_t)out_ret;

    int32_t f10 = self->f10;
    if (f10 >= 0) {
        if (f10 != GAME_VAR(int32_t, 0x5ebee4)) {
            self->f10 = -1;
            GAME_VAR(int32_t, 0x5ebee4) = -1;
            return 0xffffffffu;
        }
        uint16_t x = (uint16_t)(self->f18 ^ bx);
        if ((x & 0x3f) != 0) {
            self->f10 = -1;
            GAME_VAR(int32_t, 0x5ebee4) = -1;
            return 0xffffffffu;
        }
        if ((x & 0x3fc0) != 0) {
            self->f10 = -1;
            GAME_VAR(int32_t, 0x5ebee4) = -1;
            return 0xffffffffu;
        }
        GAME_VAR(int32_t, 0x5ebee4) = -1;
        return ((uint32_t)f10 & 0xffff0000u) | (uint32_t)x;
    }

    {
        int32_t g = GAME_VAR(int32_t, 0x5ebee4);
        if (g < 0) {
            GAME_VAR(int32_t, 0x5ebee4) = -1;
            return (uint32_t)g;
        }
        if (g != 9) {
            uint8_t cl = (uint8_t)(GAME_VAR(uint8_t, Duel_Seats) ^ (uint8_t)bx);
            if (cl & 1) {
                GAME_VAR(int32_t, 0x5ebee4) = -1;
                return (uint32_t)g;
            }
        }
    }

    {
        uint32_t obj = GAME_VAR(uint32_t, 0x5f33e0);
        uint32_t vtbl = *(uint32_t *)(uintptr_t)obj;
        uint8_t ok = (uint8_t)CALL_THIS(*(uint32_t *)(uintptr_t)(vtbl + 0x2c), obj);
        if (ok == 0) {
            uint32_t self2 = GAME_VAR(uint32_t, Keys_Object);
            uint32_t r2 = CALL(Keys_IsPressed, (uint8_t *)(uintptr_t)self2, 6);
            if ((uint8_t)r2 == 0) {
                GAME_VAR(int32_t, 0x5ebee4) = -1;
                return r2;
            }
        }
    }

    self->f18 = bx;
    int32_t g2 = GAME_VAR(int32_t, 0x5ebee4);
    self->f10 = g2;
    self->f14 = 0;
    GAME_VAR(int32_t, 0x5ebee4) = -1;
    return (uint32_t)g2;
}
