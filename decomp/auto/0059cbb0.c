#include "../types/events.h"

/* Dragon Capture Jar: while it is active, every face-up dragon in attack position turns to defense */
GAME_FN(0x59cbb0, CDECLCALL, uint32_t, Field_RunDragonCaptureJar, (void)) {
    uint32_t turn_player = Duel_Phase & 1;
    uint32_t found = 0;
    int32_t count = (int32_t)CALL(Field_CountActiveBoth, KIND_DRAGON_CAPTURE_JAR);
    uint32_t player, place;
    if (count <= 0) return 0;
    for (player = 0; (int32_t)player < 2; player++) {
        uint32_t flags_addr = ADDR(Place_Flags) + (player & 1) * 0xd44;
        for (place = 0; (int32_t)place < 5; place++, flags_addr += 0x90) {
            uint16_t flags;
            if ((GAME_VAR(uint32_t, flags_addr - 6) & 0xfff) == 0) continue;    /* no card in this place */
            flags = GAME_VAR(uint16_t, flags_addr);
            if (!(flags & 2)) continue;         /* not face up */
            if (flags & 1) continue;            /* in defense position */
            if ((uint16_t)CALL(Monster_Race, player, place) == 1) found = 1;    /* a dragon */
        }
    }
    if (!found) return 0;
    {
        uint32_t event = (1 - turn_player) ? 0xffffffff : 0;
        event = (event & 0x8000) | EVENT_SHOW_WORKING;
        CALL(Event_Post, event, KIND_DRAGON_CAPTURE_JAR, 1, 0);
    }
    for (player = 0; (int32_t)player < 2; player++) {
        uint32_t flags_addr = ADDR(Place_Flags) + (player & 1) * 0xd44;
        for (place = 0; (int32_t)place < 5; place++, flags_addr += 0x90) {
            uint16_t flags;
            if ((GAME_VAR(uint32_t, flags_addr - 6) & 0xfff) == 0) continue;
            flags = GAME_VAR(uint16_t, flags_addr);
            if (!(flags & 2)) continue;
            if (flags & 1) continue;
            if ((uint16_t)CALL(Monster_Race, player, place) == 1) {
                uint32_t jar_id = CALL(Card_FromKind, KIND_DRAGON_CAPTURE_JAR) & 0xffff;
                CALL(Monster_SwitchPositionBy, player, place, 0, 0, jar_id);
            }
        }
    }
    return 1;
}
