#include "../cards.h"

/* advances the tutorial's bust-up animation, or clears its state on the first call */
GAME_FN(0x40b670, CDECLCALL, uint32_t, Command_ClearTutorialBustUp, (void)) {
    if (STEP != 0) {
        void *bust = FIELD(void *, DuelField_Instance, 0x133c);
        uint32_t busy = CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, bust, 0), 4), bust);
        if (busy & 0xff) return busy;
        END_COMMAND();
        return Command_State;
    }

    NEXT_STEP();
    uint8_t *bust = FIELD(uint8_t *, DuelField_Instance, 0x133c);
    FIELD(uint8_t, bust, 0xc4) = 0;
    return (uint32_t)bust;
}
