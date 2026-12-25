#include "../types/duel.h"

/* 500 life for each one out when a monster is summoned */
GAME_FN(0x59cb10, CDECLCALL, void, Field_RunJenis, (uint32_t side, int32_t idx)) {
    for (int32_t pass = 0; pass < 2; pass++) {
        uint32_t s = pass == 0 ? side : 1 - side;
        for (int32_t i = 0; i < 5; i++) {
            if ((s != side || i != idx) && CALL(Place_HasActive, s, i, KIND_JENIS_LIGHTSWORN_MENDER) != 0) {
                Place *place = PLACE_OF(s, i);
                CALL(Event_ShowEffect, s, place->card.id, i);
                CALL(Player_GainLife, s, 500);
            }
        }
    }
}
