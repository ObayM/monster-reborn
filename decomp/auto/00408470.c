#include "../decomp.h"

/* state machine step: advances the low bits of the state word at Command_State */
GAME_FN(0x408470, CDECLCALL, void, sub_408470, (int32_t param)) {
    uint32_t side = (GAME_VAR(uint32_t, Event_Current) & 0xffff) >> 15;
    uint32_t amt = GAME_VAR(uint16_t, 0xa550a2);
    int flag;
    uint32_t v, g;
    if (param == 0) amt = (uint32_t)(-(int32_t)amt);
    flag = GAME_VAR(uint16_t, 0xa550a6) != 0;
    v = GAME_VAR(uint32_t, Command_State);
    switch (v & 0x7f) {
    case 0:
        g = GAME_VAR(uint32_t, 0x5f3280);
        if (((*(uint8_t *)(g + 0xed8)) | (*(uint8_t *)(g + 0xe98))) == 0) {
            CALL(sub_47c4f0, (side << 6) + g + 0xe68, amt, 0xffffffff, 1);
            v = GAME_VAR(uint32_t, Command_State);
        }
        GAME_VAR(uint32_t, Command_State) = v ^ (((v + 1) ^ v) & 0x7f);
        return;
    case 1: {
        uint32_t base, a, b;
        g = GAME_VAR(uint32_t, 0x5f3280);
        base = g + 0xe68;
        a = CALL_THIS(((uint32_t *)*(uint32_t *)(base + 0x40))[1], base + 0x40) & 0xff;
        b = CALL_THIS(((uint32_t *)*(uint32_t *)base)[1], base) & 0xff;
        if ((a | b) != 0) return;
        if (flag) {
            CALL(sub_403ce0, side, amt);
        }
        v = GAME_VAR(uint32_t, Command_State);
        GAME_VAR(uint32_t, Command_State) = ((((v + 1) ^ v) & 0x7f) ^ v) & 0xffffc07f;
        return;
    }
    case 2: {
        uint32_t it, end;
        g = GAME_VAR(uint32_t, 0x5f3280);
        it = *(uint32_t *)(g + 0x132c);
        if (it != *(uint32_t *)(g + 0x1330)) {
            do {
                uint32_t obj = *(uint32_t *)(it + 4);
                if ((CALL_THIS(((uint32_t *)*(uint32_t *)obj)[1], obj) & 0xff) != 0) return;
                it += 0x10;
                end = *(uint32_t *)(g + 0x1330);
            } while (it != end);
        }
        v = GAME_VAR(uint32_t, Command_State);
        v ^= ((((v & 0xffffff80u) + 0x80) ^ v) & 0x3f80);
        GAME_VAR(uint32_t, Command_State) = v;
        if ((v & 0x3f80) > 0x500) {
            GAME_VAR(uint32_t, Command_State) = v ^ (((v + 1) ^ v) & 0x7f);
        }
        return;
    }
    case 3:
        g = GAME_VAR(uint32_t, 0x5f3280);
        CALL(sub_47c4f0, (side << 6) + g + 0xe68, amt, 0xffffffff, 0);
        v = GAME_VAR(uint32_t, Command_State);
        GAME_VAR(uint32_t, Command_State) = v ^ (((v + 1) ^ v) & 0x7f);
        return;
    case 4: {
        uint32_t base, a, b;
        g = GAME_VAR(uint32_t, 0x5f3280);
        base = g + 0xe68;
        a = CALL_THIS(((uint32_t *)*(uint32_t *)base)[1], base) & 0xff;
        b = CALL_THIS(((uint32_t *)*(uint32_t *)(base + 0x40))[1], base + 0x40) & 0xff;
        if ((a | b) == 0) {
            CALL(sub_44ba00);
            GAME_VAR(uint32_t, Command_State) = GAME_VAR(uint32_t, Command_State) & 0xffffbfffu;
        }
        return;
    }
    default:
        return;
    }
}
