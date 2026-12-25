#include "../decomp.h"

/* updates a status word and notifies a subsystem when its low bits are clear; otherwise polls a virtual method and clears a flag on failure */
GAME_FN(0x40b9c0, CDECLCALL, uint32_t, Command_ClearTutorialFrame, (void)) {
    uint32_t status = Command_State;

    if ((status & 0x7f) == 0) {
        uint32_t updated = status ^ ((((status + 1u) ^ status) & 0x7fu));
        Command_State = updated;

        uint32_t base = (uint32_t)DuelField_Instance;
        uint32_t target = *(uint32_t *)(base + 0x133c) + 0x224;
        return CALL_FAST(AT_Spotlight_Hide, target, base);
    } else {
        uint32_t base = (uint32_t)DuelField_Instance;
        uint32_t obj = *(uint32_t *)(base + 0x133c);
        uint32_t vtbl = *(uint32_t *)obj;
        uint32_t result = CALL_THIS(*(uint32_t *)(vtbl + 4), obj);

        if ((result & 0xff) == 0) {
            uint32_t status2 = Command_State & 0xffffbfffu;
            Command_State = status2;
            return status2;
        }
        return result;
    }
}
