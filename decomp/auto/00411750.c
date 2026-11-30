#include "../decomp.h"

/* returns the lazily created object in slot idx (16-byte slots), creating and initializing it at 800x600 on first use */
GAME_FN(0x411750, THISCALL, uint32_t, sub_411750_411750, (uint32_t self, uint32_t idx)) {
    uint32_t edi = self + (idx << 4);
    if (FIELD(uint32_t, edi, 8) == 0) {
        uint32_t obj = CALL_CDECL(0x54d760);
        uint32_t esi = edi + 4;
        CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, edi, 4), 4), esi);
        if (obj != 0) {
            FIELD(uint32_t, esi, 4) = obj;
            FIELD(uint32_t, esi, 0xc) = esi;
            FIELD(uint32_t, esi, 8) = esi;
        }
        {
            uint32_t o = FIELD(uint32_t, edi, 8);
            CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, o, 0), 0x68), o, 800, 600, 0);
        }
        FIELD(uint8_t, FIELD(uint32_t, edi, 8), 0x7a) = 1;
        return FIELD(uint32_t, edi, 8);
    }
    return FIELD(uint32_t, edi, 8);
}
