#include "../decomp.h"

/* Initialises a COM-style device wrapper: clears its state, creates an object from the global factory, configures it, and sets the flag at +0x210. Returns 0 on success, or 7, 8 or 9 for the failing step. */
GAME_FN(0x4a6720, THISCALL, uint32_t, DirectKeyboard_Open, (uint32_t *self)) {
    uint32_t i;
    uint32_t *objp;
    uint32_t *obj;
    uint32_t *factory;
    uint32_t arg;

    CALL(DirectKeyboard_Close, self);
    FIELD(uint32_t, self, 4) = 0;
    for (i = 0; i < 0x80; i++) {
        FIELD(uint32_t, self, 8 + i * 4) = 0;
    }
    objp = (uint32_t *)((uint8_t *)self + 0x20c);
    factory = (uint32_t *)FIELD(uint32_t, DirectInput_Object, 4);
    if (CALL_STD(((uint32_t *)*factory)[3], factory, 0x5ddb50, objp, 0) != 0) {
        return 7;
    }
    obj = (uint32_t *)*objp;
    if (CALL_STD(((uint32_t *)*obj)[0x2c / 4], obj, 0x5ddc98) != 0) {
        obj = (uint32_t *)*objp;
        if (obj != NULL) {
            CALL_STD(((uint32_t *)*obj)[2], obj);
            *objp = 0;
        }
        return 8;
    }
    {
        uint32_t fn = ((uint32_t *)*(uint32_t *)*objp)[0x34 / 4];
        arg = CALL_STD(AT_WinApp_GetCurrentWindow, 6);
        if (CALL_STD(fn, *objp, arg) != 0) {
            obj = (uint32_t *)*objp;
            if (obj != NULL) {
                CALL_STD(((uint32_t *)*obj)[2], obj);
                *objp = 0;
            }
            return 9;
        }
    }
    FIELD(uint8_t, self, 0x210) = 0;
    CALL(WindowHandlers_AddForCurrentThread, self ? (uint32_t)((uint8_t *)self + 0x208) : 0);
    if (FIELD(uint8_t, self, 0x210) == 0) {
        obj = (uint32_t *)*objp;
        if (CALL_STD(((uint32_t *)*obj)[0x1c / 4], obj) != 0) {
            FIELD(uint8_t, self, 0x210) = 0;
            return 0;
        }
    }
    FIELD(uint8_t, self, 0x210) = 1;
    return 0;
}
