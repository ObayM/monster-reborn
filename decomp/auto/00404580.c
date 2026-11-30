#include "../decomp.h"

/* per-frame update: every 128th tick queue new objects on the game's list, otherwise poll list entries */
GAME_FN(0x404580, CDECLCALL, void, sub_404580, (void)) {
    uint32_t loc[4];
    uint32_t obj;
    uint32_t ctx;
    uint32_t list;

    if ((GAME_VAR(uint8_t, 0xa558ac) & 0x7f) == 0) {
        obj = CALL_CDECL(0x54a1d0, 0xa0);
        if (obj != 0) obj = CALL_THIS(0x4516a0, obj);
        ctx = GAME_VAR(uint32_t, 0x5f3280);
        list = ctx + 0x1328;
        CALL_THIS(0x40c3b0, (uint32_t)loc, 0, 0);
        CALL_THIS(((uint32_t *)loc[0])[1], (uint32_t)loc);
        if (obj != 0) {
            loc[1] = obj;
            loc[3] = (uint32_t)loc;
            loc[2] = (uint32_t)loc;
        }
        CALL_THIS(0x40c3e0, list, FIELD(uint32_t, list, 8), (uint32_t)loc);
        CALL_THIS(0x40c240, (uint32_t)loc);

        if (CALL_CDECL(0x44b990) != 0) {
            obj = CALL_CDECL(0x54a1d0, 0xa0);
            if (obj != 0) obj = CALL_THIS(0x455d90, obj);
            ctx = GAME_VAR(uint32_t, 0x5f3280);
            list = ctx + 0x1328;
            CALL_THIS(0x40c3b0, (uint32_t)loc, 0, 0);
            CALL_THIS(((uint32_t *)loc[0])[1], (uint32_t)loc);
            if (obj != 0) {
                loc[1] = obj;
                loc[3] = (uint32_t)loc;
                loc[2] = (uint32_t)loc;
            }
            CALL_THIS(0x40c3e0, list, FIELD(uint32_t, list, 8), (uint32_t)loc);
            CALL_THIS(0x40c240, (uint32_t)loc);
        }

        if (CALL_CDECL(0x44b980) != 0) {
            obj = CALL_CDECL(0x54a1d0, 0xa4);
            if (obj != 0) obj = CALL_THIS(0x456100, obj);
            ctx = GAME_VAR(uint32_t, 0x5f3280);
            loc[1] = 0;
            loc[0] = 0x5da438;
            loc[3] = 0;
            list = ctx + 0x1328;
            loc[2] = 0;
            CALL_THIS(GAME_VAR(uint32_t, 0x5da43c), (uint32_t)loc);
            if (obj != 0) {
                loc[1] = obj;
                loc[3] = (uint32_t)loc;
                loc[2] = (uint32_t)loc;
            }
            CALL_THIS(0x40c3e0, list, FIELD(uint32_t, list, 8), (uint32_t)loc);
            CALL_THIS(0x40c240, (uint32_t)loc);
        }

        {
            uint32_t v = GAME_VAR(uint32_t, 0xa558ac);
            GAME_VAR(uint32_t, 0xa558ac) = v ^ (((v + 1) ^ v) & 0x7f);
        }
        return;
    }

    {
        uint32_t c = GAME_VAR(uint32_t, 0x5f3280);
        uint32_t it = FIELD(uint32_t, c, 0x132c);
        uint32_t endp = c + 0x1330;
        if (it != FIELD(uint32_t, c, 0x1330)) {
            do {
                uint32_t o = FIELD(uint32_t, it, 4);
                uint32_t r = CALL_THIS(((uint32_t *)FIELD(uint32_t, o, 0))[1], o);
                if ((r & 0xff) != 0) return;
                it += 0x10;
            } while (it != FIELD(uint32_t, endp, 0));
        }
        GAME_VAR(uint32_t, 0xa558ac) = GAME_VAR(uint32_t, 0xa558ac) & 0xffffbfff;
    }
}
