#include "../decomp.h"

/* sets up a 0x6c-byte request struct and calls a vtable method on the object from singleton ThreadTable_GetDisplay, then stores two values into this+0x3c/0x40 */
GAME_FN(0x4abe30, THISCALL, uint32_t, Surface_CreatePrimary, (uint32_t *self, char *flag, uint32_t a, uint32_t b)) {
    uint32_t buf[27];
    uint32_t *obj;
    uint32_t i;

    CALL_THIS(((uint32_t *)*self)[0x5c / 4], self);
    CALL_THIS(((uint32_t *)*self)[0xd8 / 4], self);
    obj = (uint32_t *)FIELD(uint32_t, CALL(ThreadTable_GetDisplay), 8);
    if (obj == NULL) {
        return 1;
    }
    if ((uint8_t)CALL(Display_IsFullscreen, CALL(ThreadTable_GetDisplay)) == 0) {
        *flag = 0;
    }
    for (;;) {
        for (i = 0; i < 27; i++) buf[i] = 0;
        buf[0] = 0x6c;
        if (*flag != 0) {
            buf[1] = 0x21;
            buf[26] = 0x218;
            buf[5] = 1;
        } else {
            buf[1] = 1;
            buf[26] = 0x200;
        }
        if (CALL_STD(((uint32_t *)*obj)[0x18 / 4], obj, buf, self + 1, 0) == 0) {
            break;
        }
        if (*flag == 0) {
            return 1;
        }
        *flag = 0;
    }
    if (a != 0 && b != 0) {
        self[0x3c / 4] = a;
        self[0x40 / 4] = b;
    } else {
        CALL(Display_GetSize, CALL(ThreadTable_GetDisplay), self + 0x3c / 4, self + 0x40 / 4);
    }
    CALL(Surface_InitFromDirectDraw, self);
    if (self[0x74 / 4] == 2) {
        FIELD(uint8_t, self, 0x7c) = 1;
    }
    return 0;
}
