#include "../decomp.h"

/* attempts to create and register a pooled object when a game state condition and flag match */
GAME_FN(0x403e10, CDECLCALL, void, sub_403e10, (uint32_t param1, uint32_t param2)) {
    if (CALL_CDECL(0x44b9b0) != 0) {
        return;
    }
    if (CALL_CDECL(0x44b980) != 0) {
        return;
    }
    if (param1 != ((~GAME_VAR(uint8_t, 0xa54e5c)) & 1u)) {
        return;
    }

    uint8_t *obj = (uint8_t *)CALL_CDECL(0x54a1d0, 0x18u);
    if (obj == NULL) {
        CALL_CDECL(0x44bad0, 0u);
        return;
    }

    uint32_t id = 0x1000004bu + (param2 != 0);
    CALL_THIS(0x45cf80, obj, 1u);

    FIELD(uint32_t, obj, 0x10) = id;
    FIELD(uint32_t, obj, 0x14) = 0;
    FIELD(uint32_t, obj, 0x00) = 0x5da3fc;

    if (id != 0) {
        CALL_CDECL(0x5c03d0, id, 0);
    } else {
        FIELD(uint8_t, obj, 0x04) = 0;
    }

    CALL_CDECL(0x44bad0, obj);
}
