#include "../cards.h"

GAME_FN(0x578250, CDECLCALL, uint32_t, Fighter_BanishBy, (uint8_t *card, uint32_t second, uint32_t how))
{
    uint32_t chosen = GAME_VAR(uint16_t, ADDR(Battle_State)), player = second ? chosen >> 1 & 1 : chosen & 1, i = (second ? chosen >> 11 : chosen >> 8) & 7;
    uint32_t *there = (uint32_t *)(ADDR(Battle_AttackerCard) + second * 0x90), id = *there & 0xfff;
    if (TYPE(EFFECT_ID(card)) == 0x16 && CALL(Monster_IgnoresSpells, player, i) || !id) return 0;
    if (KIND(id) >= 0x780 && KIND(id) <= 0x783) send_message(player ? 0x8079 : 0x79, i << 8 | 0xff, 1, 0);
    else {
        uint32_t owner = *there >> 12 & 1;
        if (OWNER(card) != player) how |= 1;
        send_message(0x8f, ((i & 0x7f) | 0xff80) << 1 | player, owner | 0x11e, how);
    }
    CALL(Place_DestroyDependents, there, player, i, how);
    return 1;
}
