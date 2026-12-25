#include "../decomp.h"

/* the id of the card with this serial number, wherever it lies */
GAME_FN(0x568b90, CDECLCALL, uint32_t, Card_IdFromSerial, (uint32_t serial)) {
    uint32_t location = CALL(Card_FindLocation, serial);
    if (location == 0x1000) {
        return 0;
    }
    return CALL(Card_IdAt, location & 0xff, (location >> 8) & 0xff, (int32_t)(location >> 16)) & 0xffff;
}
