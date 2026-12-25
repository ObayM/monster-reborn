#include "../types/duel.h"

/* the other player's monsters and ones it wants to lose */
GAME_FN(0x5ae9c0, CDECLCALL, uint32_t, Cpu_PickCheapTribute, (uint32_t player, uint32_t skip, uint32_t for_summon)) {
    uint32_t me = player;
    uint32_t place;
    uint32_t stats[3];
    uint32_t base, p;

    for (place = 0; (int32_t)place < 5; place++) {
        if (CALL(Cpu_CanTribute, me, 1 - me, place, for_summon) != 0) {
            uint32_t spot = ((place & 0xff) << 8) | ((1 - me) & 0xff);
            if (skip != spot) {
                return spot;
            }
        }
    }

    base = ADDR(Place_Card) + (me & 1) * 0x351 * 4;

    p = base;
    for (place = 0; (int32_t)place < 5; place++, p += 0x90) {
        if ((FIELD(uint16_t, p, 0) & 0xfff) != 0 &&
            skip != (((place & 0xff) << 8) | (me & 0xff)) &&
            CALL(Place_HasMark, me, place, KIND_CHANGE_OF_HEART) != 0 &&
            CALL(Cpu_CanTribute, me, me, place, for_summon) != 0) {
            return ((place & 0xff) << 8) | (me & 0xff);
        }
    }

    p = base;
    for (place = 0; (int32_t)place < 5; place++, p += 0x90) {
        uint32_t id = FIELD(uint16_t, p, 0) & 0xfff;
        if (id != 0 &&
            skip != (((place & 0xff) << 8) | (me & 0xff)) &&
            ((FIELD(uint32_t, p, 0) >> 12) & 1) == me) {
            uint32_t kind = CALL(Card_Kind, id) & 0xffff;
            if ((kind == KIND_SANGAN || kind == KIND_WITCH_OF_THE_BLACK_FOREST) &&
                CALL(Cpu_CanTribute, me, me, place, for_summon) != 0) {
                return ((place & 0xff) << 8) | (me & 0xff);
            }
        }
    }

    p = base;
    for (place = 0; (int32_t)place < 5; place++, p += 0x90) {
        if ((FIELD(uint16_t, p, 0) & 0xfff) != 0 &&
            skip != (((place & 0xff) << 8) | (me & 0xff))) {
            if (CALL(Place_CountAttached, me, place, KIND_EKIBYO_DRAKMORD) != 0 ||
                CALL(Place_CountAttached, me, place, KIND_BLAST_SPHERE) != 0 ||
                CALL(Place_CountAttached, me, place, KIND_NIGHTMARE_WHEEL) != 0 ||
                CALL(Place_CountAttached, me, place, KIND_SHADOW_SPELL) != 0 ||
                CALL(Place_CountAttached, me, place, KIND_SPELLBINDING_CIRCLE) != 0) {
                return ((place & 0xff) << 8) | (me & 0xff);
            }
        }
    }

    if (for_summon != 0) {
        return 0xffffffff;
    }

    /* from here for_summon holds the strongest monster it will still pay for, player the pick */
    for_summon = 0x514;
    player = 0xffffffff;
    p = base;
    for (place = 0; (int32_t)place < 5; place++, p += 0x90) {
        uint32_t id = FIELD(uint16_t, p, 0) & 0xfff;
        if (id != 0) {
            uint32_t spot = (((place & 0xff) << 8) & 0xffff) | (me & 0xff);
            if (spot != skip &&
                CALL(Cpu_CanTribute, me, me, place, 0) != 0 &&
                (uint16_t)CALL(Card_Frame, id) == 0) {
                int32_t attack, defense, better;
                CALL(Monster_CalcStats, me, place, stats);
                attack = (int32_t)stats[1];
                defense = (int32_t)stats[2];
                better = (attack > defense) ? attack : defense;
                if ((uint32_t)better <= for_summon) {
                    player = spot;
                    for_summon = (uint32_t)better;
                }
            }
        }
    }
    return player;
}
