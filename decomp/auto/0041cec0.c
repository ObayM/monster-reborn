#include "../decomp.h"

/* thin cdecl wrapper: runs the object at global Duel_CardViews through method CardViews_AnyMoving and keeps the low byte */
GAME_FN(0x41cec0, CDECLCALL, uint8_t, CardViews_IsBusy, (void)) {
    return (uint8_t)(CALL(CardViews_AnyMoving, Duel_CardViews) & 0xff);
}
