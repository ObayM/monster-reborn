#include "../types/events.h"

/* a monster beaten in battle is taken off the table, and the effects that answer to that are queued */
GAME_FN(0x577cf0, CDECLCALL, uint32_t, Monster_DestroyInBattle, (uint32_t player, int32_t place, Place *card_place, int32_t was_attacked, uint32_t cause)) {
    uint32_t word = card_place->card.word;
    if ((word & 0xfff) == 0) return word;
    if (place >= PLACE_SPELL) return word;

    uint32_t kind = (uint16_t)CALL(Card_Kind, word & 0xfff);
    if (kind >= KIND_INSECT_MONSTER_TOKEN) {
        kind = (uint16_t)CALL(Card_Kind, card_place->card.id);
        if (kind <= KIND_SLIME_TOKEN) {
            CALL(Event_Post, EVENT_OF(player, EVENT_DESTROY_IN_BATTLE), (uint32_t)place, 0, (uint32_t)(was_attacked != 0));
            goto done;
        }
    }

    if (CALL(Field_CountActiveBoth, KIND_DARK_MAGICIAN_OF_CHAOS) != 0) {
        CALL(Event_Post, EVENT_OF(player, EVENT_DESTROY_IN_BATTLE), (uint32_t)place, 1, (uint32_t)(was_attacked != 0));
        goto done;
    }

    CALL(Event_Post, EVENT_OF(player, EVENT_DESTROY_IN_BATTLE), (uint32_t)place, 0, (uint32_t)(was_attacked != 0));
    CALL(Field_CountCoffinSeller, card_place->card.owner, 1);
    kind = (uint16_t)CALL(Card_Kind, card_place->card.id);

    if (kind > KIND_GIANT_RAT) goto beyond_rat;
    if (kind == KIND_GIANT_RAT) goto queue_effect;
    if (kind > KIND_THE_IMMORTAL_OF_THUNDER) goto beyond_immortal;
    if (kind == KIND_THE_IMMORTAL_OF_THUNDER) goto check_ready;
    if (kind > KIND_BLACK_PENDANT) goto beyond_pendant;
    if (kind == KIND_BLACK_PENDANT) goto queue_effect;
    if (kind == KIND_SANGAN) goto queue_effect;
    if (kind == KIND_AXE_OF_DESPAIR) goto queue_effect;
    goto done;

beyond_pendant:
    if (kind < KIND_HORN_OF_LIGHT) goto done;
    if (kind <= KIND_HORN_OF_THE_UNICORN) goto queue_effect;
    if (kind == KIND_MALEVOLENT_NUZZLER) goto queue_effect;
    goto done;

beyond_immortal:
    if (kind > KIND_SWORD_OF_DEEP_SEATED) goto beyond_sword;
    if (kind == KIND_SWORD_OF_DEEP_SEATED) goto queue_effect;
    if (kind == KIND_WINGED_SAGE_FALCOS) goto queue_effect;
    if (kind == 0x23d) goto queue_effect;
    goto done;

beyond_sword:
    if (kind == KIND_WINGED_KURIBOH) goto queue_effect;
    goto done;

beyond_rat:
    if (kind > KIND_MYSTIC_TOMATO) goto beyond_tomato;
    if (kind == KIND_MYSTIC_TOMATO) goto queue_effect;
    if (kind - KIND_UFO_TURTLE > 0xa) goto done;
    switch (kind) {
    case KIND_UFO_TURTLE: case KIND_GIANT_GERM: case KIND_NIMBLE_MOMONGA:
    case KIND_SHINING_ANGEL: case KIND_MOTHER_GRIZZLY: case KIND_FLYING_KAMAKIRI_1:
        goto queue_effect;
    case KIND_SPEAR_CRETIN:
        goto check_ready;
    default:
        goto done;
    }

beyond_tomato:
    if (kind > KIND_REVIVAL_JAM) goto necrofear;
    if (kind == KIND_REVIVAL_JAM) goto queue_effect;
    if (kind == KIND_BEAST_OF_GILFER) goto queue_effect;
    if (kind == 0x4e9) goto queue_effect;
    goto done;

necrofear:
    if (kind != KIND_DARK_NECROFEAR) goto done;
    word = card_place->card.word;
    uint32_t owner_bit = (word >> 12) & 1;
    if (player != owner_bit) goto done;
    if (was_attacked == 0) goto done;
    uint32_t serial = owner_bit + ((word >> 24) & 0x7f) * 2;
    if (CALL(Card_IsProhibited, word & 0xfff, serial) != 0) goto done;
    word = card_place->card.word;
    serial = ((word >> 12) & 1) + ((word >> 24) & 0x7f) * 2;
    CALL(Event_ShowEffectAt, player, 0xe, word & 0xfff, serial);
    word = card_place->card.word;
    uint32_t mark = (((word >> 24) & 0x7f) * 2 + ((word >> 12) & 1)) & 0xff;
    CALL(Player_AddMark, player, word & 0xfff, (mark << 8) | LINK_MARK);
    goto done;

check_ready:
    if (FIELD(uint8_t, card_place, 7) & 2) goto done;
    goto queue_effect;

queue_effect:
    word = card_place->card.word;
    CALL(Effect_Queue, ((word & 0xfffff549) << 19) | (word & 0xfff) | 0x2a4e0000,
         ((word >> 12) & 1) + ((word >> 24) & 0x7f) * 2, cause);
    goto done;

done:
    word = card_place->card.word;
    if ((uint16_t)CALL(Card_Kind, word & 0xfff) == KIND_CHIMERA_THE_FLYING_MYTHICAL_BEAST) {
        word = card_place->card.word;
        CALL(Effect_Queue, (word & 0xfff) | (player << 31) | 0x2a5f0000,
             ((word >> 12) & 1) + ((word >> 24) & 0x7f) * 2, cause);
    }
    CALL(Trigger_Post, Duel_Phase & 1, 0x15, cause);
    return CALL(Place_DestroyDependents, card_place, player, (uint32_t)place, (uint32_t)(was_attacked != 0) + 6);
}
