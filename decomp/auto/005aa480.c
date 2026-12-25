#include "../types/cursor.h"

/* whether the player confirmed his pick */
GAME_FN(0x5aa480, CDECLCALL, uint32_t, Pick_IsConfirmed, (void)) {
    CALL(CardView_EnableHoverGlow);
    return Input_Pressed & INPUT_CONFIRM;
}
