#include "../decomp.h"

/* Builds a response string into param_1 according to the selector state at Trigger_State. */
GAME_FN(0x597b50, CDECLCALL, uint32_t, sub_597b50, (uint8_t *param_1))
{
    uint8_t buf[256];
    uint32_t sel;
    uint32_t idx;
    uint32_t type;
    uint32_t value;
    uint32_t h;
    uint32_t base;
    uint32_t u;
    uint32_t sel4;
    uint32_t sel2;
    uint32_t off;
    uint32_t id;
    uint32_t r;
    uint32_t t;
    int code;

    *param_1 = 0;
    sel = GAME_VAR(uint32_t, Trigger_State);
    if ((sel & 0x7f00u) == 0)
        goto done;

    idx = (sel >> 8) & 0x7fu;
    type = *(const uint8_t *)(0xa55c95u + idx);
    value = *(const uint32_t *)(0xa55ca4u + idx * 4u);

    if (type - 1u > 0x1du)
        goto br;

    code = 0;
    switch (type) {
    case 1:
        code = 0x102;
        break;
    case 3:
        code = 0xfb;
        break;
    case 5:
    case 6:
    case 7:
    case 8:
        base = (type == 5) ? 0xfcu : (type == 6) ? 0xfeu : (type == 7) ? 0x100u : 0xafu;
        code = (int)(base + (((value >> 8) & 1u) ^ (GAME_VAR(uint32_t, Duel_Seats) & 1u)));
        break;
    case 0x0a:
        code = 0xb2;
        break;
    case 0x0b:
        code = 0xb3;
        break;
    case 0x0c:
        code = 0xb4;
        break;
    case 0x0d:
        h = GAME_VAR(uint32_t, Battle_State);
        if ((h & 0x3800u) < 0x2001u) {
            CALL(Format_PercentD, buf, 0x10a, value & 0xffffu);
            CALL(Format_PercentD, param_1, buf, value >> 16);
        }
        goto br;
    case 0x0e:
        code = (int)(0xbau - (((((~GAME_VAR(uint32_t, Duel_Seats)) & 1u) != ((value >> 24) & 0xfu)) ? 1u : 0u)));
        break;
    case 0x10:
        code = (int)(0xbdu + (((((value >> 16) & 0xffu) == ((~GAME_VAR(uint32_t, Duel_Seats)) & 1u)) ? 1u : 0u)));
        break;
    case 0x12:
        code = (int)(0xb6u + ((GAME_VAR(uint32_t, Duel_Seats) & 1u) ^ (GAME_VAR(uint32_t, Battle_State) & 1u)));
        break;
    case 0x13:
        h = GAME_VAR(uint32_t, Battle_State);
        if ((h & 0x3800u) < 0x2001u) {
            u = h & 0xffffu;
            sel4 = (u >> 1) & 1u;
            sel2 = (u >> 11) & 7u;
            off = sel4 * 0xd44u + sel2 * 0x90u;
            id = *(const uint16_t *)(Place_Card + off) & 0xfffu;
            if (id != 0 && (*(const uint8_t *)(Place_Flags + off) & 2u) != 0) {
                r = CALL(Card_Name, id);
                CALL(Format_ExpandString, param_1, 0xb1, r);
            }
        }
        goto br;
    case 0x15:
        code = 0xb8;
        break;
    case 0x16:
        code = 0x110;
        break;
    case 0x17:
        code = 0xc1;
        break;
    case 0x18:
        code = 0xc2;
        break;
    case 0x19:
        code = 0xc3;
        break;
    case 0x1a:
        code = 0xc4;
        break;
    case 0x1b:
        code = (int)(0xc5u + ((((value & 0xffu) == ((~GAME_VAR(uint32_t, Duel_Seats)) & 1u)) ? 1u : 0u)));
        break;
    case 0x1c:
        if ((value & 0x4000u) != 0) {
            code = 0x10b;
        } else {
            t = (value >> 18) & 0xfu;
            if (t == 0xb)
                code = 0xc7;
            else if (t == 0xe)
                code = 0x10c;
            else
                goto br;
        }
        break;
    case 0x1d:
        code = 0xc8;
        break;
    case 0x1e:
        code = (int)(0xc9u + ((((value & 0xffu) == ((~GAME_VAR(uint32_t, Duel_Seats)) & 1u)) ? 1u : 0u)));
        break;
    default:
        goto br;
    }

    CALL(Text_Copy, param_1, code);
br:
    CALL(Text_Append, param_1, (const char *)0x5eb5d8);
done:
    return CALL(Text_Append, param_1, 0x10du);
}
