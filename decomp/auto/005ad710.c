#include "../decomp.h"

GAME_FN(0x5ad710, CDECLCALL, void, sub_5ad710, (void)) {
    uint16_t ax = GAME_VAR(uint16_t, 0xa5508e);
    GAME_VAR(uint16_t, 0xa55090) = GAME_VAR(uint16_t, 0xa55090) & 0x8000;
    GAME_VAR(uint16_t, 0xa55092) = GAME_VAR(uint16_t, 0xa55092) & 0xff00;
    ax = (ax & 0xf01f) | 0x3;
    GAME_VAR(uint16_t, 0xa5508e) = ax;
}
