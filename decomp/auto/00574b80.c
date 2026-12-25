#include "../types/events.h"

/* a stolen monster that is turned face down stays with its new player */
GAME_FN(0x574b80, CDECLCALL, void, Monster_KeepController, (uint32_t player, uint32_t place))
{
    uint32_t side = player & 1;
    uint32_t link_count = *(const uint16_t *)(uintptr_t)(ADDR(Place_LinkCount) + place * 0x90 + side * 0xd44);
    int32_t link = (int32_t)link_count - 1;
    if (link < 0) {
        return;
    }
    /* walks the links backwards: entry is links[link].kind, link_from[link] sits 0x40 below it */
    uint32_t entry = ADDR(Place_LinkKind) + 2 * ((uint32_t)link + place * 0x48 + side * 0x6a2);
    for (;;) {
        uint8_t link_type = *(const uint8_t *)(uintptr_t)entry;
        uint16_t from = *(const uint16_t *)(uintptr_t)(entry - 0x40);
        if ((link_type & 0x0f) == LINK_EQUIP) {
            uint32_t from_player = from & 0xff;
            uint32_t from_place = from >> 8;
            uint32_t offset = from_place * 0x90 + (from_player & 1) * 0xd44;
            uint32_t id = *(const uint32_t *)(uintptr_t)(ADDR(Place_Card) + offset) & 0xfff;
            if (id != 0 &&
                (*(const uint8_t *)(uintptr_t)(ADDR(Place_Flags) + offset) & 2) != 0 &&
                (*(const uint8_t *)(uintptr_t)(ADDR(Place_State) + offset) & 0x20) == 0) {
                uint32_t card_id = (uint32_t)(*(const uint16_t *)(uintptr_t)(ADDR(Place_Card) + offset) & 0xfff);
                uint32_t card_kind = CALL(Card_Kind, card_id) & 0xffff;
                uint32_t value;
                if (card_kind == KIND_SNATCH_STEAL || card_kind == KIND_DARK_NECROFEAR) {
                    value = from_player;
                } else if (card_kind == KIND_THE_MASK_OF_REMNANTS) {
                    value = (uint32_t)*(const uint16_t *)(uintptr_t)(ADDR(Place_Value) + offset);
                } else {
                    goto next;
                }
                {
                    uint32_t event_number = (player != 0 ? 0x8000 : 0) | EVENT_SET_LINK;
                    uint32_t event_spot = (((uint32_t)link & 0xff) << 8) | (place & 0xff);
                    uint32_t event_card = (uint32_t)(*(const uint16_t *)(uintptr_t)(ADDR(Place_Card) + offset) & 0xfff);
                    uint32_t event_link = ((value & 0xff) << 8) | LINK_CONTROL_MARK;
                    CALL(Event_Post, event_number, event_spot, event_card, event_link);
                }
                return;
            }
        }
next:
        link--;
        entry -= 2;
        if (link < 0) {
            return;
        }
    }
}
