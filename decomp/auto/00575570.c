#include "../types/events.h"

/* Ameba, Griggle and Ekibyo Drakmord: what they do when a monster's control changes */
GAME_FN(0x575570, CDECLCALL, void, Monster_ControlChanged, (uint32_t from, uint32_t to)) {
    uint32_t from_player = from & 0xff;
    uint32_t from_place = (from >> 8) & 0xff;
    uint32_t to_player = to & 0xff;
    uint32_t to_place = (to >> 8) & 0xff;
    uint32_t base;

    if (from_player == to_player) return;

    base = from_place * 0x90 + (from_player & 1) * 0xd44;

    if ((*(uint8_t *)(ADDR(Place_Flags) + base) & 2) == 0) return;

    if (*(uint16_t *)(ADDR(Place_LinkCount) + base) != 0) {
        uint32_t i = 0;
        uint32_t link = base + ADDR(Place_LinkKind);
        do {
            uint16_t equip_spot = *(uint16_t *)(link - 0x40);
            uint32_t equip_player = equip_spot & 0xff;
            uint32_t equip_place = (equip_spot >> 8) & 0xff;
            uint32_t equip_kind = *(uint8_t *)link;

            if ((equip_kind & 0xf) == LINK_EQUIP) {
                uint32_t equip_base = equip_place * 0x90 + (equip_player & 1) * 0xd44;
                uint32_t equip_id = *(uint16_t *)(ADDR(Place_Card) + equip_base) & 0xfff;
                if ((CALL(Card_Kind, equip_id) & 0xffff) == KIND_EKIBYO_DRAKMORD) {
                    uint32_t event = EVENT_SET_COUNTER | ((equip_player != 0) ? 0x8000 : 0);
                    CALL(Event_Post, event, equip_place, 0, 0);
                }
            }
            i++;
            link += 2;
        } while ((int32_t)i < (int32_t)(uint32_t)*(uint16_t *)(ADDR(Place_LinkCount) + base));
    }

    {
        uint32_t card_id = *(uint16_t *)(ADDR(Place_Card) + base) & 0xfff;
        uint32_t kind = CALL(Card_Kind, card_id) & 0xffff;

        if (kind == KIND_AMEBA) {
            uint32_t shown_id, event;
            if (to_place >= 5) return;
            if ((*(uint8_t *)(ADDR(Place_FlagsHigh) + base) & 2) == 0) return;
            shown_id = *(uint16_t *)(ADDR(Place_Card) + base) & 0xfff;
            CALL(Event_ShowEffect, to_player, shown_id, to_place);
            CALL(Player_TakeDamage, to_player, 2000);
            event = EVENT_SET_EFFECT_READY | ((to_player != 0) ? 0x8000 : 0);
            CALL(Event_Post, event, to_place, 0, 0);
        } else if (kind == KIND_GRIGGLE) {
            uint32_t shown_id, event;
            if (to_place >= 5) return;
            if ((*(uint8_t *)(ADDR(Place_FlagsHigh) + base) & 2) == 0) return;
            shown_id = *(uint16_t *)(ADDR(Place_Card) + base) & 0xfff;
            CALL(Event_ShowEffect, to_player, shown_id, to_place);
            CALL(Player_GainLife, from_player, 3000);
            event = EVENT_SET_EFFECT_READY | ((to_player != 0) ? 0x8000 : 0);
            CALL(Event_Post, event, to_place, 0, 0);
        }
    }
}
