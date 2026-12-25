#include "../types/duel.h"

/* a destroyed monster takes the cards tied to it off the table with it */
GAME_FN(0x574d10, CDECLCALL, uint32_t, Monster_DestroyAttached, (uint32_t player, int32_t place, uint32_t include_traps))
{
    uint32_t spot_offset = (uint32_t)place * 0x90 + (player & 1) * 0xd44;
    uint16_t count = *(const volatile uint16_t *)(uintptr_t)(ADDR(Place_LinkCount) + spot_offset);

    if (count != 0) {
        uint32_t link_addr = ADDR(Place_LinkKind) + spot_offset;
        uint32_t link = 0;

        do {
            uint8_t link_type = (*(const volatile uint8_t *)(uintptr_t)link_addr) & 0xf;
            /* where the tied card lies, 0x40 before the link itself: player, place from bit 8 */
            uint16_t from = *(const volatile uint16_t *)(uintptr_t)(link_addr - 0x40);
            uint32_t from_player = (uint32_t)(from & 0xff);
            uint32_t from_place = (uint32_t)((from >> 8) & 0xff);
            uint32_t other_offset = from_place * 0x90 + (from_player & 1) * 0xd44;

            if (link_type == LINK_EQUIP || link_type == LINK_EQUIP_MARK || link_type == LINK_ABSORBED) {
                if ((*(const volatile uint32_t *)(uintptr_t)(ADDR(Place_Card) + other_offset) & 0xfff) != 0) {
                    CALL(Place_Destroy, from_player, from_place, 0, 0);
                }
            } else if (link_type == LINK_TARGET || link_type == LINK_WHILE_OUT || link_type == 7 || link_type == LINK_FIELD) {
                uint32_t kind = CALL(Card_Kind,
                    (uint32_t)(*(const volatile uint16_t *)(uintptr_t)(ADDR(Place_Card) + other_offset) & 0xfff)
                ) & 0xffff;

                if (kind == KIND_SHADOW_SPELL || kind == KIND_MASK_OF_DISPEL) {
                    if ((*(const volatile uint8_t *)(uintptr_t)(ADDR(Place_State) + other_offset) & 0x20) == 0) {
                        CALL(Place_Destroy, from_player, from_place, 0, 0);
                    }
                } else if (kind == KIND_SPELLBINDING_CIRCLE || kind == KIND_CALL_OF_THE_HAUNTED) {
                    if ((*(const volatile uint8_t *)(uintptr_t)(ADDR(Place_State) + other_offset) & 0x20) == 0 &&
                        include_traps != 0) {
                        CALL(Place_Destroy, from_player, from_place, 0, 0);
                    }
                }
            }

            link++;
            link_addr += 2;
        } while ((int32_t)link <
                 (int32_t)(uint16_t)(*(const volatile uint16_t *)(uintptr_t)(ADDR(Place_LinkCount) + spot_offset)));
    }

    uint32_t result = (uint32_t)place;
    if (place < 5) {
        result = CALL(Field_DropLinksTo, player, place);
    }
    return result;
}
