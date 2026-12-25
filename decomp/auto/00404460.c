#include "../decomp.h"

/* Looks up the record for the currently signaled event index/kind, arms it (or runs its check) and updates the 7-bit tag counter at Command_State */
GAME_FN(0x404460, CDECLCALL, void, sub_404460, (void)) {
    uint32_t dword = GAME_VAR(uint32_t, Event_Arg2);
    uint32_t idx = (dword >> 8) & 0xff;
    uint32_t kind = dword & 0xff;
    uint32_t a = (uint32_t)GAME_VAR(uint16_t, Event_Arg1);
    uint32_t flag = (uint32_t)GAME_VAR(uint8_t, Event_Arg3) & 1;

    if (flag) {
        uint32_t v = GAME_VAR(uint32_t, Command_State);
        uint32_t t = ((v + 1) ^ v) & 0x7f;
        v ^= t;
        GAME_VAR(uint32_t, Command_State) = v;
        if ((v & 0x7f) >= 0xf) {
            /* and dh, 0xbf : clear bit 14 */
            GAME_VAR(uint32_t, Command_State) = v & ~0x4000u;
            return;
        }
        if (v & 2) {
            CALL(sub_449780, a, idx + kind);
        }
        return;
    }

    if (kind == 0xe) {
        uint32_t rec = CALL(Record_GetSubBlock, a, 0xe);
        uint32_t v = GAME_VAR(uint32_t, Command_State);
        if ((v & 0x7f) == 0) {
            uint32_t t = ((v + 1) ^ v) & 0x7f;
            v ^= t;
            GAME_VAR(uint32_t, Command_State) = v;
            FIELD(uint32_t, (void *)rec, 0x18) = 1;
            FIELD(uint32_t, (void *)rec, 0x1c) = 0x100;
            return;
        }
        {
            void *vt = (void *)FIELD(uint32_t, (void *)rec, 0);
            uint32_t fn = FIELD(uint32_t, vt, 4);
            uint32_t r = CALL_THIS(fn, rec);
            if ((uint8_t)r != 0) {
                return;
            }
        }
        GAME_VAR(uint32_t, Command_State) = GAME_VAR(uint32_t, Command_State) & ~0x4000u;
        return;
    }

    {
        uint32_t rec = CALL(Slot_GetEntry, a, kind, idx);
        if (rec != 0) {
            uint32_t v = GAME_VAR(uint32_t, Command_State);
            if ((v & 0x7f) == 0) {
                uint32_t t = ((v + 1) ^ v) & 0x7f;
                v ^= t;
                GAME_VAR(uint32_t, Command_State) = v;
                FIELD(uint32_t, (void *)rec, 0x18) = 1;
                FIELD(uint32_t, (void *)rec, 0x1c) = 0x100;
                return;
            }
            {
                void *vt = (void *)FIELD(uint32_t, (void *)rec, 0);
                uint32_t fn = FIELD(uint32_t, vt, 4);
                uint32_t r = CALL_THIS(fn, rec);
                if ((uint8_t)r != 0) {
                    return;
                }
            }
        }
    }
    GAME_VAR(uint32_t, Command_State) = GAME_VAR(uint32_t, Command_State) & ~0x4000u;
}
