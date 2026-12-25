#include "../decomp.h"

/* checks a global mode byte and posts an event derived from the argument's word at +2, returning a response code */
GAME_FN(0x584440, CDECLCALL, uint32_t, sub_584440, (void *param)) {
    uint32_t eax = (uint32_t)GAME_VAR(uint8_t, 0xa55c8a);
    eax = (eax & 0xFFu) - 0x7Eu;
    if (eax == 0) {
        uint16_t w = FIELD(uint16_t, param, 2);
        uint32_t r = CALL(Event_Post_5b9170, ((uint32_t)(w & 1u) << 15) | 0x60u, 1, 0, 0);
        return r & 0xFFFF0000u;
    }
    eax--;
    if (eax == 0) {
        uint16_t w = FIELD(uint16_t, param, 2);
        uint32_t r = CALL(Event_Post_5b9170, ((uint32_t)(w & 1u) << 15) | 0xD6u, 1, 0, 0);
        return (r & 0xFFFF0000u) | 0x7Eu;
    }
    eax--;
    if (eax != 0) {
        return eax & 0xFFFF0000u;
    }
    return 0x7Fu;
}
