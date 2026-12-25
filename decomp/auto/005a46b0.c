#include "../types/events.h"

/* End of turn: a face-up Fang of Critias puts its lasting mark on itself once enough turns have passed */
GAME_FN(0x5a46b0, CDECLCALL, uint32_t, EndPhase_FangOfCritias, (uint32_t player)) {
    if ((Duel_ListState & 0x7f00) > 0x400)
        return 1;
    do {
        uint32_t slot = (Duel_ListState >> 8) & 0x7f;
        Place *place = PLACE_OF(player, slot);
        uint32_t id = place->card.id;
        if (id != 0 && place->face_up && (uint16_t)CALL(Card_Kind, id) == KIND_THE_FANG_OF_CRITIAS) {
            int32_t mark = (int32_t)CALL(Place_FindMark, player, slot, KIND_THE_FANG_OF_CRITIAS);
            if (mark >= 0) {
                uint32_t value = place->links[mark].value;
                if ((value & 1) == 0 && (int32_t)Duel_Turn > (int32_t)(value >> 1)) {
                    if (CALL(Card_IsProhibited, id, Card_Serial(place->card.word)) == 0)
                        CALL(Event_ShowEffect, player, id, slot);
                    CALL(Event_Post, EVENT_OF(player, EVENT_SET_LINK), (mark & 0xff) << 8 | (slot & 0xff),
                         CALL(Card_FromKind, KIND_THE_FANG_OF_CRITIAS), KIND_DESPAIR_FROM_THE_DARK);
                    uint32_t state = Duel_ListState;
                    GAME_VAR(uint16_t, ADDR(Duel_ListState)) ^= (uint16_t)((((state & 0xff00) + 0x100) ^ state) & 0x7f00);
                    return 0;
                }
            }
        }
        uint32_t state = Duel_ListState;
        GAME_VAR(uint16_t, ADDR(Duel_ListState)) ^= (uint16_t)((((state & 0xff00) + 0x100) ^ state) & 0x7f00);
    } while ((Duel_ListState & 0x7f00) <= 0x400);
    return 1;
}
