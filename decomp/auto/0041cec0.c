#include "../decomp.h"

/* thin cdecl wrapper: runs the object at global Duel_CardViews through method CardViews_AnyMoving and keeps the low byte */
GAME_FN(0x41cec0, CDECLCALL, uint8_t, CardViews_IsBusy, (void)) {
    uint32_t r = CALL(CardViews_AnyMoving, Duel_CardViews);
    return (uint8_t)(r & 0xff);
}
