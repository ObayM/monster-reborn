#include "../types/keys.h"

/* clears the disabled flag, asks about shift, then restores the flag */
GAME_FN(0x479b30, CDECLCALL, uint32_t, GameKeys_IsShiftHeld, (void)) {
    GameKeys *keys = Keys_Object;
    uint8_t old_disabled = keys->disabled;
    keys->disabled = 0;
    uint32_t held = CALL(Keys_IsHeld, keys, KEY_SHIFT);
    keys->disabled = old_disabled;
    return held & 0xff;
}
