#include "../decomp.h"

/* CoCreateInstance a COM object into this+4, then call its vtable slot 0x48; if anything fails the pointer is cleared and 1 returned */
GAME_FN(0x4a6020, THISCALL, uint32_t, DirectDraw_Create, (uint32_t self, uint32_t flag)) {
    uint32_t *com = (uint32_t *)(self + 4);
    uint32_t hr = WIN32(CoCreateInstance, ADDR(Com_ClsidDirectDraw), 0, 7, ADDR(Com_IidDirectDraw), com);
    if (hr != 0) {
        *com = 0;
        return 1;
    }
    uint32_t **iface = (uint32_t **)*com;
    if ((flag & 0xff) != 0) {
        if (CALL_STD(iface[0][0x48 / 4], iface, 2) == 0) {
            return 0;
        }
        iface = (uint32_t **)*com;
    }
    if (CALL_STD(iface[0][0x48 / 4], iface, 0) == 0) {
        return 0;
    }
    *com = 0;
    return 1;
}
