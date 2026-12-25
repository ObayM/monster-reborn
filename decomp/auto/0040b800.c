#include "../decomp.h"

/* per-frame update: toggles low bits of a global counter, or polls an object and clears a flag when it reports idle */
GAME_FN(0x40b800, CDECLCALL, void, Command_ClearTutorialText, (void)) {
    uint32_t v = Command_State;
    if ((v & 0x7f) == 0) {
        v = v ^ (((v + 1) ^ v) & 0x7f);
        Command_State = v;
        uint8_t *obj = *(uint8_t **)((uint32_t)DuelField_Instance + 0x133c);
        *(uint8_t *)(obj + 0x170) = 0;
        return;
    }
    uint32_t obj = *(uint32_t *)((uint32_t)DuelField_Instance + 0x133c);
    uint32_t vtbl = *(uint32_t *)obj;
    uint32_t r = CALL_THIS(*(uint32_t *)(vtbl + 4), obj);
    if ((uint8_t)r == 0) {
        uint32_t x = Command_State;
        x &= ~0x4000u;
        Command_State = x;
    }
}
