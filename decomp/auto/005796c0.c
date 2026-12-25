#include "../decomp.h"

/* resolves a card action for a side (param_1 & 1): fetches the slot's card, forces result 10 for a type-0x16/2 card, then posts the event */
GAME_FN(0x5796c0, CDECLCALL, uint32_t, sub_5796c0, (uint32_t side, int32_t idx, uint32_t extra)) {
    uint32_t res = CALL(Field_FindFreeSpellZone, side);
    uint32_t s = side & 1;
    uint32_t card = GAME_VAR(uint32_t, Player_Hand + (uint32_t)(idx + (int32_t)(s * 0x351)) * 4) & 0xfff;
    if ((uint16_t)CALL(Card_Type, card) == 0x16) {
        if ((uint16_t)CALL(Card_SpellIcon, card) == 2) {
            if (GAME_VAR(uint32_t, 0xa56314 + s * 0x351 * 4) & 0xfff) {
                CALL(Place_Destroy, side, 10, 0, card);
            }
            res = 10;
        }
    }
    CALL(Player_PayChainEnergy, side);
    uint32_t ex = extra & 0xff;
    uint32_t packed = ((res & 0xff) << 8) | ((uint32_t)idx & 0xff);
    uint32_t r = CALL(Card_Kind, card, packed, ex);
    uint32_t flag = ((side != 0) ? 0x8000u : 0u) | 0xcf;
    CALL(Event_Post, flag, r, packed, ex);
    return res;
}
