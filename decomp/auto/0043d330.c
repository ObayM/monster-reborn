#include "../decomp.h"

/* resets three global object registries and destroys this object's embedded subobjects */
GAME_FN(0x43d330, THISCALL, uint32_t, sub_43d330_43d330, (uint32_t *self)) {
    uint32_t v;
    uint32_t obj;
    uint32_t *pObj;

    self[0] = 0x5dac94;
    v = GAME_VAR(uint32_t, 0x5f3020) - 1;
    GAME_VAR(uint32_t, 0x5f3020) = v;
    if (v == 0) {
        obj = GAME_VAR(uint32_t, 0x5f3024);
        if (obj != 0) {
            pObj = (uint32_t *)obj;
            CALL_THIS(((uint32_t *)pObj[0])[0x34 / 4], pObj, 1);
            GAME_VAR(uint32_t, 0x5f3024) = 0;
        }
    }

    self[0] = 0x5da868;
    v = GAME_VAR(uint32_t, 0x5f2fd0) - 1;
    GAME_VAR(uint32_t, 0x5f2fd0) = v;
    if (v == 0) {
        obj = GAME_VAR(uint32_t, 0x5f2fd4);
        if (obj != 0) {
            CALL_THIS(0x41eed0, (uint32_t *)obj);
            CALL_CDECL(0x54a2d0, obj);
            GAME_VAR(uint32_t, 0x5f2fd4) = 0;
        }
        obj = GAME_VAR(uint32_t, 0x5f2fd8);
        if (obj != 0) {
            pObj = (uint32_t *)obj;
            CALL_THIS(((uint32_t *)pObj[0])[0x34 / 4], pObj, 1);
            GAME_VAR(uint32_t, 0x5f2fd8) = 0;
        }
    }

    self[0xac / 4] = 0x5da720;
    v = GAME_VAR(uint32_t, 0x5f33e8) - 1;
    GAME_VAR(uint32_t, 0x5f33e8) = v;
    if (v == 0) {
        obj = GAME_VAR(uint32_t, 0x5f33ec);
        if (obj != 0) {
            pObj = (uint32_t *)obj;
            CALL_THIS(((uint32_t *)pObj[0])[0x34 / 4], pObj, 1);
            GAME_VAR(uint32_t, 0x5f33ec) = 0;
        }
    }

    CALL_THIS(0x41eed0, (uint32_t *)((uint8_t *)self + 0x54));
    return CALL_THIS(0x45cfe0, self);
}
