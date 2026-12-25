#include "../decomp.h"

typedef struct ActionParam {
    uint16_t id;    /* 0x00 */
    uint16_t value; /* 0x02 */
    uint8_t  flags; /* 0x04 */
} ActionParam;
_Static_assert(offsetof(ActionParam, id) == 0, "id");
_Static_assert(offsetof(ActionParam, value) == 2, "value");
_Static_assert(offsetof(ActionParam, flags) == 4, "flags");

/* advances the card/action state machine and returns the next state */
GAME_FN(0x58b040, CDECLCALL, uint16_t, sub_58b040, (ActionParam *param)) {
    uint8_t buffer[256];
    uint8_t state;

    if (param->flags & 4) {
        return 0;
    }

    state = GAME_VAR(uint8_t, Ask_RunStep);
    switch (state) {
    case 0x1a:
    case 0x7e:
        if (GAME_VAR(uint16_t, Dialog_Answer) != 0) {
            uint32_t p = (uint32_t)(param->value & 1);
            uint32_t id = (uint32_t)param->id;
            CALL(Table_FindAndCopy, p, id, 0xa55c90u);
            return 0x7d;
        }
        goto LAB_0058b25a;

    case 0x1b:
        goto LAB_0058b167;

    case 100:
        CALL(Event_Post, (uint16_t)(param->value << 15) | 0x60u, 1, 0, 0);
        /* fallthrough */
    case 99:
        CALL(Trigger_Release);
        return 0;

    case 0x7d: {
        uint32_t r = CALL(Card_Kind, (uint32_t)param->id);
        int16_t s = (int16_t)r;
        if (s == 0x45a) {
            uint32_t p = (uint32_t)(param->value & 1);
            CALL(Summon_Special, p, 0xa55c90u, 1, 0, 0, 0xd, p);
            return 0x1b;
        }
        if (s == 0x45b) {
            uint32_t p = (uint32_t)(param->value & 1);
            CALL(Summon_Special, p, 0xa55c90u, 0, 1, 0, 0xd, p);
            return 0x1b;
        }
        if (s == 0x51b) {
            uint32_t p = (uint32_t)(param->value & 1);
            CALL(Summon_Special, p, 0xa55c90u, 0, 1, 0, 0xd, p);
            return 100;
        }
        return 0x1b;
    }

    case 0x80: {
        uint32_t r = CALL(Card_Kind, (uint32_t)param->id);
        int16_t s = (int16_t)r;
        if (s == 0x45a) {
            uint32_t p = (uint32_t)(param->value & 1);
            CALL(Player_TakeDamage, 1u - p, 500);
        } else if (s == 0x45b) {
            uint32_t p = (uint32_t)(param->value & 1);
            CALL(Player_GainLife, p, 1000);
        }
        return 0x7f;
    }

    case 0x7f:
        break;

    default:
        return 0;
    }

    if (CALL(Field_CountFreeZones, (uint32_t)(param->value & 1)) == 0) {
        return 0;
    }
    if (CALL(Player_CanSpecialSummon, (uint32_t)(param->value & 1)) == 0) {
        return 0;
    }
    {
        uint32_t x = (GAME_VAR(uint32_t, Duel_Seats) >> 1) & 3u;
        int idx = (int)(param->value & 1);
        if (((x >> (idx & 31)) & 1u) == 0) {
            uint32_t r = CALL(Card_Kind, (uint32_t)param->id);
            if (CALL(Selection_Build, (uint32_t)(param->value & 1), r, 0) == 0) {
                CALL(Dialog_SetText, 0x15);
                return 1;
            }
        }
    }
    CALL(Trigger_Hold);

LAB_0058b167:
    if (CALL(Field_CountFreeZones, (uint32_t)(param->value & 1)) == 0) {
        goto LAB_0058b25a;
    }
    {
        uint32_t r = CALL(Card_Kind, (uint32_t)param->id);
        if (CALL(Selection_Build, (uint32_t)(param->value & 1), r, 0) == 0) {
            goto LAB_0058b25a;
        }
        uint32_t x = (GAME_VAR(uint32_t, Duel_Seats) >> 1) & 3u;
        int idx = (int)(param->value & 1);
        if (((x >> (idx & 31)) & 1u) != 0) {
            GAME_VAR(uint16_t, Dialog_Answer) = 1;
            return 0x7e;
        }
        {
            int16_t s = (int16_t)CALL(Card_Kind, (uint32_t)param->id);
            uint32_t u4;
            uint32_t fmt;
            if (s == 0x45a) {
                u4 = CALL(Card_Name, (uint32_t)param->id);
                fmt = 0x35;
            } else if (s == 0x45b || s == 0x51b) {
                u4 = CALL(Card_Name, (uint32_t)param->id);
                fmt = 0x34;
            } else {
                goto LAB_0058b21f;
            }
            CALL(Format_ExpandString, (uint32_t)(uintptr_t)buffer, fmt, u4);
        }
    }

LAB_0058b21f:
    CALL(Dialog_SetText, (uint32_t)(uintptr_t)buffer);
    CALL(Dialog_SetKind, 1, 0);
    return (uint32_t)GAME_VAR(uint8_t, Ask_RunStep) - 1;

LAB_0058b25a:
    return (uint32_t)((GAME_VAR(uint8_t, Ask_RunStep) < 100) + 99);
}
