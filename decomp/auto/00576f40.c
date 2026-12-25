#include "../types/duel.h"

/* Witch of the Black Forest, Black Pendant and the others that do something when they leave the field */
GAME_FN(0x576f40, CDECLCALL, uint32_t, Card_QueueLeftField, (uint32_t spot, Place *place)) {
    uint32_t card_id = place->card.id;
    uint32_t player = (spot >> 8) & 1;
    uint32_t face_up = (spot >> 14) & 1;
    uint32_t from_place = (spot >> 9) & 0xf;
    uint32_t owner_is_player = (((spot >> 9) ^ spot) >> 8) & 1;
    uint32_t left_field = (~spot >> 22) & 1;
    uint32_t went_to_grave = (spot & 0x3c0000) == 0x380000;
    uint32_t kind, result;

    kind = CALL(Card_Kind, card_id);
    if ((uint16_t)kind >= KIND_INSECT_MONSTER_TOKEN) {
        kind = CALL(Card_Kind, card_id);
        if ((uint16_t)kind <= KIND_SLIME_TOKEN)
            return kind;
    }
    kind = CALL(Card_Kind, card_id) & 0xffff;
    result = kind;

    if ((int32_t)kind > KIND_UFO_TURTLE) goto L_over_ufo_turtle;
    if (kind == KIND_UFO_TURTLE) return result;
    if ((int32_t)kind > KIND_THE_IMMORTAL_OF_THUNDER) goto L_over_immortal;
    if (kind == KIND_THE_IMMORTAL_OF_THUNDER) goto L_flip_mark;
    if ((int32_t)kind > KIND_BLACK_PENDANT) goto L_above_black_pendant;
    if (kind == KIND_BLACK_PENDANT || kind == KIND_SANGAN || kind == KIND_AXE_OF_DESPAIR) goto L_leave_mark;
    return result;

L_above_black_pendant:
    if ((int32_t)kind < KIND_HORN_OF_LIGHT) return result;
    if ((int32_t)kind <= KIND_HORN_OF_THE_UNICORN) goto L_leave_mark;
    if (kind == KIND_MALEVOLENT_NUZZLER) goto L_leave_mark;
    return result;

L_over_immortal:
    if ((int32_t)kind > KIND_SWORD_OF_DEEP_SEATED) {
        result = kind - KIND_WINGED_KURIBOH;
        return result;
    }
    if (kind == KIND_SWORD_OF_DEEP_SEATED || kind == KIND_WINGED_SAGE_FALCOS) goto L_grave_mark;
    result = kind - KIND_WITCH_OF_THE_BLACK_FOREST;
    if (result != 0) return result;
    goto L_leave_mark;

L_over_ufo_turtle:
    if ((int32_t)kind > KIND_CHIMERA_THE_FLYING_MYTHICAL_BEAST) goto L_over_chimera;
    if (kind == KIND_CHIMERA_THE_FLYING_MYTHICAL_BEAST) goto L_chimera;
    result = kind - KIND_GIANT_GERM;
    if (result > 9) return result;
    if (result == 2) goto L_flip_mark;
    return result;

L_over_chimera:
    if ((int32_t)kind > KIND_REVIVAL_JAM) {
        if (kind != KIND_DARK_NECROFEAR) return result;
        goto L_necrofear;
    }
    if (kind == KIND_REVIVAL_JAM) return result;
    result = kind - KIND_BEAST_OF_GILFER;
    if (result == 0) goto L_grave_mark;
    result = result - 0xf;
    if (result != 0) return result;
    goto L_leave_mark;

L_flip_mark:
    if (left_field == 0) return result;
    result = went_to_grave;
    if (result == 0) return 0;
    if (FIELD(uint8_t, place, 7) & 2) return result;
    goto L_queue_mark;

L_grave_mark:
    result = went_to_grave;
    if (result == 0) return 0;
    goto L_queue_mark;

L_leave_mark:
    if (left_field == 0) return result;
    result = went_to_grave;
    if (result == 0) return 0;
    goto L_queue_mark;

L_queue_mark: {
    uint32_t word = place->card.word;
    uint32_t desc = ((word & 0xfffff709u) << 19) | (card_id & 0xffff) | 0x384e0000u;
    uint32_t serial = ((word >> 12) & 1) + ((word >> 24) & 0x7f) * 2;
    return CALL(Effect_Queue, desc, serial, spot);
}

L_chimera: {
    uint32_t word, desc, serial;
    result = face_up;
    if (result == 0) return 0;
    word = place->card.word;
    desc = (player << 31) | card_id | 0x385f0000u;
    serial = ((word >> 12) & 1) + ((word >> 24) & 0x7f) * 2;
    return CALL(Effect_Queue, desc, serial, spot);
}

L_necrofear: {
    uint32_t word, owner, serial, blocked;
    word = place->card.word;
    owner = (word >> 12) & 1;
    result = owner;
    if (player != owner) return result;
    if ((int32_t)from_place >= 5) return result;
    if (face_up == 0) return result;
    if (went_to_grave == 0) return result;
    if (owner_is_player == 0) return result;
    serial = owner + ((word >> 24) & 0x7f) * 2;
    blocked = CALL(Card_IsProhibited, card_id, serial);
    if (blocked != 0) return blocked;
    word = place->card.word;
    owner = (word >> 12) & 1;
    serial = owner + ((word >> 24) & 0x7f) * 2;
    CALL(Event_ShowEffectAt, owner, 0xe, card_id, serial);
    word = place->card.word;
    serial = ((((word >> 24) & 0x7f) << 1) + ((word >> 12) & 1)) & 0xff;
    return CALL_THIS(AT_Player_AddMark, serial, player, card_id, (serial << 8) | LINK_MARK);
}
}
