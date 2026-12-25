#include "../types/duel.h"

/* the ones that banish monsters from the graveyard, like Dark Necrofear */
GAME_FN(0x5ab640, CDECLCALL, uint32_t, Summon_CheckBanishing, (uint32_t player, uint32_t kind)) {
    uint32_t has_mark = CALL(Player_HasMark, player, KIND_SPIRIT_ELIMINATION);
    if (CALL(Player_CanSpecialSummon, player) == 0)
        return 0;
    if (CALL(Player_CanBanishGrave, player) == 0)
        return 0;
    if (CALL(Field_CountFreeZones, player) == 0 && has_mark == 0)
        return 0;

    uint16_t wanted_kind = (uint16_t)CALL(Card_Kind, kind);
    int32_t need;
    if (wanted_kind == KIND_DARK_NECROFEAR)
        need = 3;
    else if (wanted_kind == KIND_BLACK_LUSTER_SOLDIER_ENVOY_OF_THE_BEGINNING)
        need = 2;
    else
        need = 1;

    if (has_mark != 0) {
        const uint8_t *zones = (const uint8_t *)(ADDR(Place_Card) + (player & 1u) * 0xd44u);
        for (int place = 0; place < 5; place++) {
            const uint8_t *zone = zones + (uint32_t)place * 0x90u;
            if ((*(const uint32_t *)zone & 0xfffu) != 0) {
                uint16_t banish_kind = (uint16_t)CALL(Card_Kind, kind);
                uint32_t fits;
                if (banish_kind == KIND_DARK_NECROFEAR) {
                    fits = ((uint16_t)CALL(Monster_Race, player, (uint32_t)place) == 3);
                } else {
                    uint16_t monster_attr = (uint16_t)CALL(Monster_Attribute, player, (uint32_t)place);
                    uint16_t card_attr = (uint16_t)CALL(Card_Attribute, kind);
                    fits = (monster_attr == card_attr);
                }
                if (fits != 0) {
                    need--;
                    if (need == 0)
                        return 1;
                }
            }
        }
        return 0;
    }

    uint32_t selected_kind = CALL(Card_Kind, kind);
    uint32_t found = CALL(Selection_Build, player, selected_kind, 0);
    return ((int32_t)found >= need) ? 1 : 0;
}
