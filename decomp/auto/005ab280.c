#include "../types/duel.h"

/* The three Legendary Knights are summoned together: each one has to be on the table and tributeable. */
GAME_FN(0x5ab280, CDECLCALL, uint32_t, Summon_CheckKnightOfDestiny, (uint32_t player)) {
    uint32_t kinds[3] = { KIND_LEGENDARY_KNIGHT_TIMAEUS, KIND_LEGENDARY_KNIGHT_CRITIAS, KIND_LEGENDARY_KNIGHT_HERMOS };
    int32_t count = (int32_t)CALL(Field_CountFreeZones, player);

    if ((int32_t)CALL(Field_CountActiveBoth, KIND_MASK_OF_RESTRICT) > 0)
        return 0;

    for (int32_t n = 0; n < 3; n++) {
        uint32_t cardId = CALL(Card_FromKind, (uint16_t)kinds[n]) & 0xffff;
        int own_found = 0;
        uint32_t own_card = ADDR(Place_Card) + (player & 1) * 0xd44;
        int32_t place;

        for (place = 0; place <= 4; place++) {
            uint32_t id = *(uint32_t *)(own_card + (uint32_t)place * 0x90) & 0xfff;
            if (id == cardId) {
                if (CALL(Place_CanTribute, player, player, place) != 0) {
                    own_found = 1;
                    if (CALL(Zone_IsUsable, player, place) != 0)
                        count++;
                }
            }
        }

        uint32_t foe_flags = ADDR(Place_Flags) + (~player & 1) * 0xd44;
        int foe_found = 0;

        for (place = 0; place <= 4; place++) {
            uint32_t id = *(uint32_t *)((foe_flags - 6) + (uint32_t)place * 0x90) & 0xfff;
            if (id == cardId) {
                if (CALL(Place_CanTribute, player, 1 - player, place) != 0) {
                    if (*(uint8_t *)(foe_flags + (uint32_t)place * 0x90) & 2) {
                        foe_found = 1;
                        break;
                    }
                }
            }
        }

        if (!foe_found && !own_found)
            return 0;
    }

    return count != 0;
}
