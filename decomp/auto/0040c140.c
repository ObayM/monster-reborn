#include "../decomp.h"

/* clears flag bit 14 of 0xa558ac; if selector at 0xa550a2 == 1, looks up entry matching low16(0xa550a4) and stores its card id */
GAME_FN(0x40c140, CDECLCALL, uint32_t, sub_40c140, (void)) {
    uint32_t edi = GAME_VAR(uint32_t, 0xa550a4) & 0xffff;
    uint32_t sel = (uint32_t)GAME_VAR(uint16_t, 0xa550a2);

    if (sel - 1 == 0) {
        int esi = 0;
        int count = (int)CALL_CDECL(0x40cae0);
        if (count > 0) {
            do {
                uint32_t v = CALL_CDECL(0x40cc90, (uint32_t)esi);
                if (v == edi) {
                    uint32_t x = CALL_CDECL(0x40caf0, (uint32_t)esi);
                    uint32_t id = CALL_CDECL(0x4022e0, x);
                    GAME_VAR(uint16_t, 0xa558b4) = (uint16_t)id;
                    break;
                }
                esi = esi + 1;
                count = (int)CALL_CDECL(0x40cae0);
            } while (esi < count);
        }
    }

    {
        uint32_t e = GAME_VAR(uint32_t, 0xa558ac);
        e = e & 0xffffbfffu;
        GAME_VAR(uint32_t, 0xa558ac) = e;
        return e;
    }
}
