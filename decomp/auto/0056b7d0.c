#include "../types/duel.h"

/* nothing on the field holds it back */
GAME_FN(0x56b7d0, CDECLCALL, uint32_t, Monster_MayAttack, (uint32_t player, uint32_t place, uint32_t check_cost)) {
    uint32_t buf[3];
    uint32_t side = player & 1;
    uint32_t index = side * 0x351 + place * 0x24;   /* word offset of this place from Place_Card */
    uint32_t card_word = GAME_VAR(uint32_t, ADDR(Place_Card) + index * 4);
    uint32_t kind_id = card_word & 0xfff;
    uint32_t ignores_spells = CALL(Monster_IgnoresSpells, player, place);
    uint32_t race, attack;
    int32_t count;
    int32_t cost;
    uint32_t kind;

    if (GAME_VAR(uint32_t, ADDR(Place_State) + index * 4) & 0x40000)
        goto fail;

    card_word = GAME_VAR(uint32_t, ADDR(Place_Card) + index * 4);
    if (CALL(Card_IsProhibited, kind_id, ((card_word >> 12) & 1) + ((card_word >> 24) & 0x7f) * 2) != 0) {
        if (player != (GAME_VAR(uint32_t, ADDR(Duel_Seats)) & 1))
            return 0;
        CALL(Hint_Set, 0x10);
        return 0;
    }

    CALL(Monster_CalcStats, player, place, buf);
    race = ((buf[0] >> 16) & 0xffff) & 0xff;
    attack = buf[1];

    if (ignores_spells == 0) {
        if (CALL(Field_CountActiveBelow, player, KIND_NIGHTMARES_STEELCAGE, 2) != 0) goto fail;
        if (CALL(Field_CountActiveBelow, 1 - player, KIND_NIGHTMARES_STEELCAGE, 2) != 0) goto fail;
        if (CALL(Place_CountAttached, player, place, KIND_EKIBYO_DRAKMORD) != 0) goto fail;
        if (CALL(Place_CountAttached, player, place, KIND_NIGHTMARE_WHEEL) != 0) goto fail;
    }
    if (CALL(Place_CountAttached, player, place, KIND_SHADOW_SPELL) != 0) goto fail;
    if (CALL(Place_CountAttached, player, place, KIND_SPELLBINDING_CIRCLE) != 0) goto fail;
    if (CALL(Place_CountAttached, player, place, KIND_DARK_EYES_ILLUSIONIST) != 0) goto fail;
    if (CALL(Place_CountAttached, player, place, KIND_BLIZZARD_DRAGON) != 0) goto fail;

    if ((int32_t)CALL(Field_CountActiveBoth, KIND_GRAVITY_BIND) > 0) {
        if (((uint16_t)CALL(Card_Level, kind_id)) >= 4) goto fail;
    }
    if ((uint16_t)CALL(Card_Kind, kind_id) == KIND_ZOMBYRA_THE_DARK) {
        if (CALL(Field_CountMonsters, 1 - player) == 0) goto fail;
    }
    kind = (uint16_t)CALL(Card_Kind, kind_id);
    count = (int32_t)CALL(Field_CountActiveBoth, KIND_THOUSAND_EYES_RESTRICT);
    if (count - (int32_t)(kind == KIND_THOUSAND_EYES_RESTRICT) > 0) goto fail;

    if (CALL(Place_HasMark, player, place, KIND_HARPIE_LADY_3) != 0) goto fail;

    if (CALL(Field_CountActiveBoth, KIND_THE_DARK_DOOR) != 0) {
        count = (int32_t)CALL(Player_FindMark, player, KIND_THE_DARK_DOOR);
        if (count >= 0) {
            uint32_t again = GAME_VAR(uint32_t, ADDR(Place_Card) + index * 4);
            uint32_t serial = ((again >> 12) & 1) + ((again >> 24) & 0x7f) * 2;
            uint32_t mark_value = GAME_VAR(uint8_t, ADDR(Player_MarkValue) + (uint32_t)count * 2 + side * 0xd44);
            if (mark_value != serial) goto fail;
        }
    }

    if (check_cost == 0)
        return 1;

    if (ignores_spells == 0) {
        if (CALL(Field_CountActiveBelow, 1 - player, KIND_SWORDS_OF_REVEALING_LIGHT, 3) != 0) goto fail;
        if (CALL(Place_CountAttached, player, place, KIND_PARALYZING_POTION) != 0 && race != 7) goto fail;
        if ((int32_t)CALL(Field_CountActiveBoth, KIND_MESSENGER_OF_PEACE) > 0 && attack >= 1500) goto fail;
        if ((int32_t)CALL(Field_CountActive, 1 - player, KIND_INSECT_BARRIER) > 0 && race == 10) goto fail;
    }

    if (CALL(Race_IsForbidden, race) != 0) goto fail;

    cost = 0;
    kind = (uint16_t)CALL(Card_Kind, kind_id);
    switch (kind) {
    case KIND_DARK_ELF:
        cost = 1000;
        break;
    case KIND_TOON_DARK_MAGICIAN_GIRL:
    case KIND_TOON_GEMINI_ELF:
    case KIND_TOON_SUMMONED_SKULL:
    case KIND_BLUE_EYES_TOON_DRAGON:
        cost = 500;
        break;
    case KIND_PANTHER_WARRIOR:
    case KIND_INSECT_QUEEN:
        if (CALL(Field_CountTributes, player, ((place & 0xff) << 8) | (player & 0xff)) == 0)
            return 0;
        break;
    default:
        break;
    }

    if (ignores_spells == 0) {
        int32_t amount = (int32_t)CALL(Field_CountActive, 1 - player, KIND_GRAVEKEEPERS_SERVANT);
        uint32_t hand_limit = GAME_VAR(uint16_t, ADDR(Player_HandCount) + side * 0xd44) >> 8;
        if ((int32_t)hand_limit < amount) goto fail;
        amount = (int32_t)CALL(Field_CountActiveBoth, KIND_ARCHFIEND_INTERCEPTOR);
        cost = cost + amount * 500;
    }
    if ((int32_t)GAME_VAR(uint16_t, ADDR(Player_LifePoints) + side * 0xd44) > cost)
        return 1;

fail:
    if (player == (GAME_VAR(uint32_t, ADDR(Duel_Seats)) & 1))
        CALL(Hint_Set, 0x13);
    return 0;
}
