#include "../decomp.h"

/* Handles card-specific effects keyed by card id; many paths return the high 16 bits of a call result. */
GAME_FN(0x58d660, CDECLCALL, uint32_t, sub_58d660, (uint8_t *param_1)) {
    uint32_t esi = param_1[0x10];
    uint32_t edi = param_1[0x11];
    uint8_t *tbl = &GAME_VAR(uint8_t, Place_Card);
    uint32_t id, t, off, r;

    if (param_1[0x4] & 4)
        return 0;

    id = CALL(Card_Kind, (uint32_t)*(uint16_t *)param_1) & 0xffff;

    if (id > 0x4be) {
        if (id != 0x587)
            return 0;
        t = esi & 1;
        off = edi * 0x90 + t * 0xd44;
        if ((*(uint32_t *)(tbl + off) & 0xfff) == 0)
            return 0;
        if ((tbl[off + 6] & 2) == 0)
            return 0;
        r = CALL(Event_AddLink, (uint32_t)(param_1[2] & 1), (uint32_t)*(uint16_t *)param_1,
                       (uint32_t)*(uint16_t *)(param_1 + 0x10), 0xc);
        return r & 0xffff0000;
    }

    if (id == 0x4be) {
        uint32_t g = GAME_VAR(uint8_t, Duel_Flags);
        if ((g & 1) != 0 || (g & 2) == 0)
            return 0;
        t = esi & 1;
        off = edi * 0x90 + t * 0xd44;
        if ((*(uint32_t *)(tbl + off) & 0xfff) == 0)
            return 0;
        if ((tbl[off + 6] & 2) == 0)
            return 0;
        CALL(Event_Post, (uint32_t)(esi != 0 ? 0x803b : 0x3b), edi, 0, 0);
        r = CALL(Monster_Attack, esi, edi);
        r = CALL(Player_TakeDamage, esi, r);
        return r & 0xffff0000;
    }

    if (id == 0x420) {
        uint32_t mask = 0;
        uint32_t i;
        t = esi & 1;
        for (i = 0; i < 5; i++) {
            off = t * 0xd44 + i * 0x90;
            if ((*(uint32_t *)(tbl + off) & 0xfff) != 0 && (tbl[off + 6] & 1) == 0)
                mask |= 1u << ((esi * 16 + i) & 31);
        }
        r = CALL(Field_DestroyBy, (uint32_t)(uintptr_t)param_1, mask);
        return r & 0xffff0000;
    }

    id -= 0x44a;
    if (id == 0) {
        uint32_t g = GAME_VAR(uint8_t, Duel_Flags);
        if ((g & 1) != 0 || (g & 2) == 0)
            return 0;
        t = esi & 1;
        off = edi * 0x90 + t * 0xd44;
        if ((*(uint32_t *)(tbl + off) & 0xfff) == 0)
            return 0;
        if ((tbl[off + 6] & 2) == 0)
            return 0;
        r = CALL(Monster_Attack, esi, edi);
        r = CALL(Player_GainLife, (uint32_t)(param_1[2] & 1), r);
        return r & 0xffff0000;
    }

    return id & 0xffff0000;
}
