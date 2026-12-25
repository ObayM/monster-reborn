#include "../decomp.h"

/* maps a type id (1..8) to the address of a handler routine, written to *out; other ids leave *out untouched */
GAME_FN(0x465340, STDCALL, void, Handler_Select, (uint32_t id, uint32_t *out)) {
    switch (id) {
    case 1: *out = AT_Compare_4653e0; break;
    case 2: *out = AT_Compare_465440; break;
    case 3: *out = 0x465480; break;
    case 4: *out = AT_CompareBits20_4654c0; break;
    case 5: *out = AT_Compare_4654f0; break;
    case 6: *out = AT_Compare_465520; break;
    case 7: *out = AT_Compare_465410; break;
    case 8: *out = 0x465560; break;
    default: break;
    }
}
