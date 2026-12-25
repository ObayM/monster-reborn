#include "../types/cursor.h"

GAME_FN(0x5bf180, CDECLCALL, uint32_t, Input_HasConfirm, (void)) {
    return (Input_Pressed & INPUT_CONFIRM) != 0;
}
