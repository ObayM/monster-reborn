#include "../decomp.h"

/* attempts to create and register a pooled object when a game state condition and flag match */
GAME_FN(0x403e10, CDECLCALL, void, Sound_CreateEventObject, (uint32_t param1, uint32_t param2)) {
    if (CALL(Duel_IsMode6) != 0) {
        return;
    }
    if (CALL(Duel_IsNetGame) != 0) {
        return;
    }
    if (param1 != ((~Duel_Seats) & 1u)) {
        return;
    }

    uint8_t *obj = (uint8_t *)CALL(Mem_Alloc, 0x18u);
    if (obj == NULL) {
        CALL(DuelField_AddOverlay, 0u);
        return;
    }

    uint32_t id = 0x1000004bu + (param2 != 0);
    CALL(ScreenObject_Construct, obj, 1u);

    FIELD(uint32_t, obj, 0x10) = id;
    FIELD(uint32_t, obj, 0x14) = 0;
    FIELD(uint32_t, obj, 0x00) = ADDR(SoundCue_Vtable);

    if (id != 0) {
        CALL(Sound_Play, id, 0);
    } else {
        FIELD(uint8_t, obj, 0x04) = 0;
    }

    CALL(DuelField_AddOverlay, obj);
}
