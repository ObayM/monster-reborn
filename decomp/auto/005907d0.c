#include "../decomp.h"

GAME_FN(0x5907d0, CDECLCALL, uint16_t, Run_SwitchPosition, (uint8_t *base)) {
    if ((*(uint8_t *)(base + 4) & 4) != 0)
        return 0;

    if (CALL(Effect_TargetIsThere, base, 0, 0) == 0)
        return 0;

    uint32_t v = CALL(Effect_GetTarget, base, 0);
    uint32_t side = v & 0xff;
    uint32_t slot = (v >> 8) & 0xff;
    uint32_t offset = slot * 0x90 + (v & 1) * 0xd44;

    if ((*(uint32_t *)(ADDR(Place_Card) + offset) & 0xfff) == 0)
        return 0;
    if ((*(uint8_t *)(ADDR(Place_Flags) + offset) & 2) == 0)
        return 0;

    CALL(Place_ChangeFlag, side, slot, 0x11, 1);
    CALL(Effect_SwitchPosition, base, side, slot, 0, 0);
    return 0;
}
