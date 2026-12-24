#include "../decomp.h"

/* maps a few key codes to their scan/character codes, 0 otherwise */
GAME_FN(0x5c552e, CDECLCALL, uint32_t, KeyCode_Translate_5c552e, (uint32_t code)) {
    switch (code) {
    case 0x3a4: return 0x411;
    case 0x3a8: return 0x804;
    case 0x3b5: return 0x412;
    case 0x3b6: return 0x404;
    default:    return 0;
    }
}
