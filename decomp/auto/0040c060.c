#include "../cards.h"

GAME_FN(0x40c060, CDECLCALL, uint32_t, Command_LockTutorialInput, (void)) {
    CALL(Tutorial_SetLock, FIELD(void *, DuelField_Instance, 0x133c), Event_Arg1);
    return END_COMMAND();
}
