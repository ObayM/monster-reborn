#include "../decomp.h"

/* checks slot/selection validity for a card entry before building its selection */
GAME_FN(0x581fc0, CDECLCALL, uint32_t, Selection_CheckSlot, (uint8_t *entry)) {
    uint32_t slot = entry[2] & 1;

    if (CALL(Field_CountFreeZones, slot) == 0)
        return 0;
    if (CALL(Player_CanSpecialSummon, slot) == 0)
        return 0;

    uint8_t *table = (uint8_t *)&GAME_VAR(uint32_t, Player_State) + slot * 0xd44;
    if ((*(uint32_t *)table & 0x10000) != 0)
        return 0;

    uint32_t id = CALL(Card_Kind, (uint32_t)*(uint16_t *)entry);
    slot = entry[2] & 1;
    uint32_t res = CALL(Selection_Build, slot, id, 0);
    return ((int32_t)res > 0) ? 1 : 0;
}
