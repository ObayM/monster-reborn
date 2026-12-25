#include "../types/duel.h"

/* Skull Lair can destroy a face up monster whose level the monsters to banish from the graveyard allow */
GAME_FN(0x583240, CDECLCALL, uint32_t, CanUse_SkullLair, (Effect *effect, Effect *cause, uint32_t step)) {
    (void)cause;
    if (step != 0)
        return 0;
    if (CALL(Player_CanBanishGrave, FIELD(uint8_t, effect, 2) & 1)) {
        uint32_t count;
        if (CALL(Player_HasMark, FIELD(uint8_t, effect, 2) & 1, KIND_SPIRIT_ELIMINATION))
            count = CALL(Field_CountMonsters, FIELD(uint8_t, effect, 2) & 1);
        else
            count = CALL(Grave_CountMonsters, FIELD(uint8_t, effect, 2) & 1);
        if (count != 0) {
            for (int player = 0; player < 2; player++) {
                uint8_t *flags = (uint8_t *)&Place_Flags + (player & 1) * 0xd44;
                for (int place = 0; place < 5; place++, flags += 0x90) {
                    uint32_t id = *(uint16_t *)(flags - 6) & 0xfff;
                    if ((*flags & 2) != 0 && id != 0 && (uint16_t)CALL(Card_Level, id) != 0) {
                        uint32_t level = CALL(Card_Level, id) & 0xffff;
                        if ((int32_t)level <= (int32_t)count)
                            return 2;
                    }
                }
            }
        }
    }
    return (effect->from & 0x3000) != 0x1000 ? 3 : 0;
}
