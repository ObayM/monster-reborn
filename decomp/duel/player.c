/* What a player may do, life points and damage */
#include "../cards.h"

/* a lasting mark names its card and stays after the card is gone */
GAME_FN(0x5709d0, CDECLCALL, uint32_t, Player_HasMark, (uint32_t player, uint32_t id)) {
    return (int32_t)CALL(Place_FindMark, player, PLACE_ITSELF, id) >= 0;
}

GAME_FN(0x5709f0, CDECLCALL, uint32_t, Player_FindMark, (uint32_t player, uint32_t id)) {
    return CALL(Place_FindMark, player, PLACE_ITSELF, id);
}

/* Chain Energy: 500 life points for every card on the table */
GAME_FN(0x570a10, CDECLCALL, uint32_t, Player_CanPayChainEnergy, (uint32_t player, uint32_t id)) {
    if (CALL(Card_IsProhibited, id, 0xffffffff) != 0) {
        return 0;
    }
    int32_t limit = (int32_t)CALL(Field_CountActiveBoth, KIND_CHAIN_ENERGY) * 500;
    return PLAYER_OF(player)->life > limit;
}

GAME_FN(0x570a70, CDECLCALL, uint32_t, Player_CanNormalSummon, (uint32_t player)) {
    Place *self = PLACE_OF(player, PLACE_ITSELF);
    if (self->state & 1 << PLAYER_FLAG_NO_NORMAL_SUMMON) {
        return 0;
    }
    if (CALL(Field_CountActive, player, KIND_JAM_BREEDING_MACHINE) != 0) {
        return 0;
    }
    return CALL(Field_CountActiveBoth, KIND_THE_LAST_WARRIOR_FROM_ANOTHER_PLANET) == 0;
}

/* Light of Intervention forbids setting monsters */
GAME_FN(0x570ac0, CDECLCALL, uint32_t, Player_CanSetMonster, (uint32_t player)) {
    if (CALL(Field_CountActiveBoth, KIND_LIGHT_OF_INTERVENTION) != 0) {
        return CALL(Player_CanNormalSummon, player);
    }
    return 1;
}

GAME_FN(0x570af0, CDECLCALL, uint32_t, Player_CanSpecialSummonTokens, (uint32_t player)) {
    Place *self = PLACE_OF(player, PLACE_ITSELF);
    if (self->state & 1 << PLAYER_FLAG_NO_SPECIAL_SUMMON) {
        return 0;
    }
    if (CALL(Field_CountActiveBoth, KIND_VANITYS_FIEND) != 0) {
        return 0;
    }
    return CALL(Field_CountActiveBoth, KIND_THE_LAST_WARRIOR_FROM_ANOTHER_PLANET) == 0;
}

GAME_FN(0x570b40, CDECLCALL, uint32_t, Player_CanSpecialSummon, (uint32_t player)) {
    if (CALL(Field_CountActive, player, KIND_JAM_BREEDING_MACHINE) != 0) {
        return 0;
    }
    return CALL(Player_CanSpecialSummonTokens, player);
}

GAME_FN(0x570b70, CDECLCALL, uint32_t, Player_CanSummonSpecially, (uint32_t player, uint32_t id)) {
    if (CALL(Card_IsSpecialSummonOnly, id) == 0) {
        return 1;
    }
    return CALL(Card_IsToon, id) != 0 && CALL(Player_HasToonWorld, player) != 0;
}

/* Kycoo of the other player forbids it */
GAME_FN(0x570bb0, CDECLCALL, uint32_t, Player_CanBanishGrave, (uint32_t player)) {
    return (int32_t)CALL(Field_CountActive, 1u - player, KIND_KYCOO_THE_GHOST_DESTROYER) <= 0;
}

/* put there by Parasite Paracide, can't be discarded */
GAME_FN(0x570be0, CDECLCALL, int32_t, Hand_IsParasite, (uint32_t player, uint32_t *card)) {
    Place *self = PLACE_OF(player, PLACE_ITSELF);
    uint32_t serial = Card_Serial(*card);
    for (uint32_t i = 0; i < self->link_count; i++) {
        Link *link = &self->links[i];
        if (link->type != LINK_CONTROL_MARK) {
            continue;
        }
        uint16_t id = (uint16_t)CALL(Card_FromKind, KIND_PARASITE_PARACIDE);
        if (self->link_from[i] == id && link->value == serial) {
            return i + 1;
        }
    }
    return 0;
}

/* taken with Graverobber */
GAME_FN(0x570c70, CDECLCALL, int32_t, Player_FindStolenCard, (uint32_t player, uint32_t serial)) {
    Place *self = PLACE_OF(player, PLACE_ITSELF);
    uint16_t stolen = (uint16_t)serial;
    for (uint32_t i = 0; i < self->link_count; i++) {
        Link *link = &self->links[i];
        if (link->type != LINK_MARK) {
            continue;
        }
        uint16_t id = (uint16_t)CALL(Card_FromKind, KIND_GRAVEROBBER);
        if (self->link_from[i] == id && link->value == stolen) {
            return i + 1;
        }
    }
    return 0;
}

/* adds delta to a player's life points, kept within 0 to 65535 */
GAME_FN(0x573fb0, CDECLCALL, void, Player_ChangeLife, (uint32_t player, int32_t delta)) {
    uint16_t *life = &GAME_VAR(uint16_t, ADDR(Player_LifePoints) + (player & 1) * SIDE);
    int32_t value = (int32_t)*life + delta;
    if (delta >= 0) {
        if (value > 0xffff) value = 0xffff;
    } else if (value < 0) {
        value = 0;
    }
    *life = (uint16_t)value;
}

/* the cost of an effect: the last argument of EVENT_LOSE_LIFE stays 0, so it isn't battle damage */
GAME_FN(0x578460, CDECLCALL, void, Player_PayLife, (uint32_t player, int32_t amount)) {
    if (amount == 0) return;
    uint32_t paid = (uint32_t)amount;
    if (amount > 0xffff) paid = 0xffff;
    CALL(Event_Post, EVENT_OF(player, EVENT_LOSE_LIFE), paid, 0, 0);
}

GAME_FN(0x5784a0, CDECLCALL, uint32_t, Player_LoseLife, (uint32_t player, int32_t amount)) {
    if (amount == 0) return 0;
    if (amount > 0xffff) amount = 0xffff;
    return CALL(Event_Post, EVENT_OF(player, EVENT_LOSE_LIFE), amount, 0, 1);
}

GAME_FN(0x5784e0, CDECLCALL, void, Player_TakeDamage, (uint32_t player, int32_t amount)) {
    if (amount == 0) return;
    if (amount > 0xffff) amount = 0xffff;
    CALL(Event_Post, EVENT_OF(player, EVENT_LOSE_LIFE), (uint32_t)amount, 0, 1);
    CALL(Trigger_Post, Duel_Phase & 1, 0x10, (player & 0xffff) << 16 | (amount & 0xffff));
}

GAME_FN(0x578540, CDECLCALL, void, Battle_DealDamage, (uint32_t p1, uint32_t p2, uint16_t *p3, uint16_t *p4)) {
    uint32_t n = p2;
    uint32_t a, s, flags, t, u, v;

    if (n == 0) return;
    if ((int32_t)n > 0xffff) n = 0xffff;

    flags = *p4;
    a = p1 ^ ((p1 ^ n) & 0xffff);

    if (flags & 0x40) {
        t = *p3;
        a &= 0xff00ffff;
        u = t & 1;
        t = ((t & 0xe) << 3) | u;
        t = (t << 16) | a;
        s = 0x1000000 - ((flags & 1) << 24);
        t &= 0xffffff;
        s ^= t;
        s &= 0xfffffff;
        s |= 0x50000000;
    } else if (flags & 0x80) {
        t = flags & 0xffff;
        u = t & 1;
        t &= 0xe;
        s = (((u | 0x50) << 5) | t) << 3;
        s |= u;
        s = (s << 16) | (a & 0xffff);
    } else {
        t = flags & 0xffff;
        u = *p3;
        s = ((((t & 0xe) << 3) | (t & 1)) << 5) | (u & 0xe);
        s <<= 3;
        s |= (u & 1);
        s = (s << 16) | (a & 0xffff);
    }

    CALL(Event_Post, ((p1 != 0) ? 0x8000u : 0u) | 0x43u, n, 0, 1);

    if (((s >> 8) & 0xf0000) != (s & 0xf0000)) {
        uint32_t id = CALL(Card_Kind, (uint32_t)p3[1]) & 0xffff;
        int hit = 0;
        if (id > 0x20a) {
            if (id == 0x530 || id == 0x5e7) hit = 1;
        } else {
            if (id == 0x20a || id == 0x71 || id == 0xdb) hit = 1;
        }
        if (hit) {
            uint32_t x = (((s & 0xffff3840u) | 0x3840u) << 15) | ((s >> 4) & 0xf0000) | (uint32_t)p3[1];
            CALL(Effect_Queue, x, (uint32_t)((uint8_t *)p3)[1], s);
        }
        if (((s >> 16) & 0xf) != p1) {
            uint32_t i;
            uint32_t sel = (0xffffffffu - p1) & 1;
            uint32_t base = ADDR(SpellPlace_Card) + sel * 849u * 4u;
            for (i = 5; (int32_t)i <= 10; i++, base += 0x90) {
                uint32_t e = GAME_VAR(uint32_t, base) & 0xfff;
                uint32_t r = CALL(Card_Kind, e);
                if ((uint16_t)r == 0x415) {
                    uint32_t w = GAME_VAR(uint32_t, base + 0x8c);
                    uint32_t b6 = GAME_VAR(uint8_t, base + 6);
                    if ((((b6 >> 1) & ~(w >> 5) & ~(w >> 1)) & 1) != 0) {
                        uint32_t d = GAME_VAR(uint32_t, base);
                        uint32_t c = ((i & 0x1f) | 0x1c20) << 16;
                        uint32_t m = ((0u - (p1 + 1)) << 31) & 0x9c200000u;
                        uint32_t cnt = ((d >> 12) & 1) + ((d >> 24) & 0x7f) * 2;
                        CALL(Effect_Queue, c | m | (e & 0xffff), cnt, s);
                    }
                }
            }
        }
    }

    {
        uint16_t id2 = (uint16_t)CALL(Card_Kind, (uint32_t)p4[1]);
        if (id2 == 0x2da && (*(uint8_t *)p4 & 0xc0) == 0) {
            uint32_t hi = (s >> 24) & 0xf;
            uint32_t sh = s >> 28;
            uint16_t r = (uint16_t)CALL(Place_FindAbsorbed, hi, sh);
            if (r != 0xffff) {
                CALL(Event_ShowEffect, hi, (uint32_t)p4[1], sh);
                CALL(Player_TakeDamage, 1 - hi, s & 0xffff);
            }
        }
    }

    CALL(Trigger_Post, (uint32_t)(Duel_Phase & 1), 0xe, s);
}

/* The player gains life. */
GAME_FN(0x5787f0, CDECLCALL, void, Player_GainLife, (uint32_t player, uint32_t amount)) {
    if (amount == 0) return;
    if ((int32_t)amount > 0xffff) amount = 0xffff;

    CALL(Event_Post, EVENT_OF(player, EVENT_GAIN_LIFE), amount, 0, 1);
    CALL(Trigger_Post, Duel_Phase & 1, 0x11, ((player & 0xffff) << 16) | (amount & 0xffff));
    CALL(Field_CountRapidFireMagician, player);
}
