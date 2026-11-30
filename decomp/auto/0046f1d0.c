#include "../decomp.h"

/* sets mode, loads the kaban swap/detail text file, and resets display fields */
GAME_FN(0x46f1d0, THISCALL, void, Deck_SetKabanMode_46f1d0, (uint8_t *self, int32_t mode)) {
    FIELD(int32_t, self, 0x1e0) = mode;
    const char *name;
    if (mode - 1 == 0) {
        name = (const char *)0x5ec478;
    } else {
        name = (const char *)0x5ec490;
    }
    CALL_THIS(0x413db0, self + 0x1f0, name);
    GAME_VAR(uint32_t, 0x5f2fb4) = 0;
    FIELD(uint32_t, self, 0x1cc) = 0x7e3510;
    FIELD(uint32_t, self, 0x1d0) = 0x7e;
    FIELD(uint32_t, self, 0x1d4) = 0x101010;
    FIELD(uint32_t, self, 0x1d8) = 0x101010;
}
