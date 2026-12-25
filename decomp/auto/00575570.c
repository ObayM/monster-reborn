#include "../types/events.h"

/* Ameba, Griggle and Ekibyo Drakmord */
GAME_FN(0x575570, CDECLCALL, void, Monster_ControlChanged, (uint32_t from, uint32_t to)) {
    uint32_t from_player = from & 0xff;
    uint32_t from_place = (from >> 8) & 0xff;
    uint32_t to_player = to & 0xff;
    uint32_t to_place = (to >> 8) & 0xff;

    if (from_player == to_player) return;

    Place *place = PLACE_OF(from_player, from_place);
    if (!place->face_up) return;

    /* Ekibyo Drakmord: the monster it held changed hands, count its mark down */
    if (place->link_count != 0) {
        int32_t i = 0;
        do {
            uint32_t equip_player = place->link_from[i] & 0xff;
            uint32_t equip_place = place->link_from[i] >> 8 & 0xff;
            if (place->links[i].type == LINK_EQUIP) {
                Place *equip = PLACE_OF(equip_player, equip_place);
                if ((uint16_t)CALL(Card_Kind, equip->card.id) == KIND_EKIBYO_DRAKMORD)
                    CALL(Event_Post, EVENT_OF(equip_player, EVENT_SET_COUNTER), equip_place, 0, 0);
            }
        } while (++i < (int32_t)place->link_count);
    }

    uint32_t kind = (uint16_t)CALL(Card_Kind, place->card.id);
    if (kind == KIND_AMEBA) {
        if (to_place >= 5) return;
        if (!place->ready) return;
        CALL(Event_ShowEffect, to_player, place->card.id, to_place);
        CALL(Player_TakeDamage, to_player, 2000);
        CALL(Event_Post, EVENT_OF(to_player, EVENT_SET_EFFECT_READY), to_place, 0, 0);
    } else if (kind == KIND_GRIGGLE) {
        if (to_place >= 5) return;
        if (!place->ready) return;
        CALL(Event_ShowEffect, to_player, place->card.id, to_place);
        CALL(Player_GainLife, from_player, 3000);
        CALL(Event_Post, EVENT_OF(to_player, EVENT_SET_EFFECT_READY), to_place, 0, 0);
    }
}
