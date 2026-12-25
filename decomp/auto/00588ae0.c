#include "../decomp.h"

/* validates a slot/table entry and triggers an action through Place_AddLinkFrom */
GAME_FN(0x588ae0, CDECLCALL, uint16_t, sub_588ae0, (uint8_t *arg)) {
    uint8_t *card = arg;
    uint32_t ebx, idx, bit, word;

    if (FIELD(uint8_t, card, 4) & 4) {
        return 0;
    }
    if (CALL(sub_583470, card, 0, &arg) == 0) {
        return 0;
    }
    ebx = (uint32_t)(uintptr_t)arg;
    idx = ((ebx >> 8) & 0xff) * 0x90 + (ebx & 1) * 0xd44;
    if ((FIELD(uint8_t, (void *)Place_Flags, idx) & 2) == 0) {
        return 0;
    }
    if ((FIELD(uint32_t, (void *)Place_Card, idx) & 0xfff) == 0) {
        return 0;
    }
    bit = FIELD(uint8_t, card, 2) & 1;
    word = FIELD(uint16_t, card, 0);
    CALL(Place_AddLinkFrom, bit, word, ebx, 0xc);
    return 0;
}
