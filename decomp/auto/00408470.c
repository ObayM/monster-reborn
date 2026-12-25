#include "../decomp.h"

/* gains life when gain isn't 0, loses it otherwise */
GAME_FN(0x408470, CDECLCALL, void, Command_ChangeLife, (int32_t param)) {
    uint32_t side = (Event_Current & 0xffff) >> 15;
    uint32_t amt = Event_Arg1;
    int flag;
    uint32_t v, g;
    if (param == 0) amt = (uint32_t)(-(int32_t)amt);
    flag = Event_Arg3 != 0;
    v = Command_State;
    switch (v & 0x7f) {
    case 0:
        g = (uint32_t)DuelField_Instance;
        if (((*(uint8_t *)(g + 0xed8)) | (*(uint8_t *)(g + 0xe98))) == 0) {
            CALL(LifeDisplay_Change, (side << 6) + g + 0xe68, amt, 0xffffffff, 1);
            v = Command_State;
        }
        Command_State = v ^ (((v + 1) ^ v) & 0x7f);
        return;
    case 1: {
        uint32_t base, a, b;
        g = (uint32_t)DuelField_Instance;
        base = g + 0xe68;
        a = CALL_THIS(((uint32_t *)*(uint32_t *)(base + 0x40))[1], base + 0x40) & 0xff;
        b = CALL_THIS(((uint32_t *)*(uint32_t *)base)[1], base) & 0xff;
        if ((a | b) != 0) return;
        if (flag) {
            CALL(Reaction_OnLifeLoss, side, amt);
        }
        v = Command_State;
        Command_State = ((((v + 1) ^ v) & 0x7f) ^ v) & 0xffffc07f;
        return;
    }
    case 2: {
        uint32_t it, end;
        g = (uint32_t)DuelField_Instance;
        it = *(uint32_t *)(g + 0x132c);
        if (it != *(uint32_t *)(g + 0x1330)) {
            do {
                uint32_t obj = *(uint32_t *)(it + 4);
                if ((CALL_THIS(((uint32_t *)*(uint32_t *)obj)[1], obj) & 0xff) != 0) return;
                it += 0x10;
                end = *(uint32_t *)(g + 0x1330);
            } while (it != end);
        }
        v = Command_State;
        v ^= ((((v & 0xffffff80u) + 0x80) ^ v) & 0x3f80);
        Command_State = v;
        if ((v & 0x3f80) > 0x500) {
            Command_State = v ^ (((v + 1) ^ v) & 0x7f);
        }
        return;
    }
    case 3:
        g = (uint32_t)DuelField_Instance;
        CALL(LifeDisplay_Change, (side << 6) + g + 0xe68, amt, 0xffffffff, 0);
        v = Command_State;
        Command_State = v ^ (((v + 1) ^ v) & 0x7f);
        return;
    case 4: {
        uint32_t base, a, b;
        g = (uint32_t)DuelField_Instance;
        base = g + 0xe68;
        a = CALL_THIS(((uint32_t *)*(uint32_t *)base)[1], base) & 0xff;
        b = CALL_THIS(((uint32_t *)*(uint32_t *)(base + 0x40))[1], base + 0x40) & 0xff;
        if ((a | b) == 0) {
            CALL(DuelField_UpdateMusic);
            Command_State = Command_State & 0xffffbfffu;
        }
        return;
    }
    default:
        return;
    }
}
