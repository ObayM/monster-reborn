#include "../types/chain.h"
#include "../types/cursor.h"

/* a tribute was picked for the ritual: take its level off what the summon still needs */
static void Ritual_PayLevel(uint32_t level)
{
    uint16_t step = GAME_VAR(uint16_t, ADDR(Ask_RunStep));
    uint32_t cost = GAME_VAR(uint32_t, ADDR(Ask_CostStep)) & 0xff;
    int32_t left = (int32_t)(step >> 8) - (int32_t)level;
    GAME_VAR(uint16_t, ADDR(Ask_RunStep)) = (left < 0 ? 0 : left & 0xff) << 8 | (step & 0xff);
    uint32_t lowest = (int32_t)level < (int32_t)cost ? level : cost;
    CHAIN_STATE.cost_step ^= (lowest ^ cost) & 0xff;
}

/* the low byte of from, where the player is */
#define SPELL_PLAYER(spell) (*(uint8_t *)((spell) + 2) & 1u)

/* the player clicked a card to pay for a ritual summon */
GAME_FN(0x5995e0, THISCALL, uint32_t, Ritual_ClickTribute, (uint32_t self))
{
    uint32_t spell = (uint32_t)(CHAIN_STATE.links + CHAIN_STATE.count) - sizeof(Effect);
    CALL(Ritual_Find, (self & 0xffff0000u) | ((Effect *)spell)->id);

    if (Command_State & 0x4000u)
        return 0;
    if (Event_Count != 0)
        return 0;

    int32_t zone = (int32_t)CALL(Field_FindFreeZone, SPELL_PLAYER(spell));
    uint32_t mask = PICK_SET_MONSTER | PICK_MONSTER | PICK_IN_ATTACK | PICK_IN_DEFENSE;
    if (zone >= 0)
        mask |= PICK_HAND;
    if (CALL(Pick_ClickedOn, mask << 16 | mask) == 0)
        goto done;

    uint32_t place = CURSOR.now.place;
    if (place == PLACE_MONSTER) {
        uint32_t player = CURSOR.now.player;
        uint32_t index = CURSOR.now.index;
        uint32_t card = FIELD(uint16_t, &Place_Card, index * sizeof(Place) + (player & 1) * sizeof(Player)) & 0xfff;
        if (CALL(Ritual_CanPay, spell, player, PLACE_MONSTER, index) == 0)
            goto done;
        if (CALL(Pick_IsConfirmed) == 0)
            goto done;
        Ritual_PayLevel(CALL(Card_Level, card) & 0xffffu);
        CALL(Place_Tribute, CURSOR.now.player, CURSOR.now.index);
    } else if (place == PLACE_HAND) {
        uint32_t owner = SPELL_PLAYER(spell);
        uint32_t player = CURSOR.now.player;
        if (owner != player)
            return 0;
        uint32_t index = CURSOR.now.index;
        uint32_t wordaddr = ADDR(Player_Hand) + 4u * (index + 0x351u * owner);
        uint32_t card = *(uint16_t *)wordaddr & 0xfff;
        if (CALL(Ritual_CanPay, spell, owner, PLACE_HAND, index) == 0)
            goto done;
        if (CALL(Pick_IsConfirmed) == 0)
            goto done;
        Ritual_PayLevel(CALL(Card_Level, card) & 0xffffu);
        uint32_t paid = CALL(Card_At, SPELL_PLAYER(spell), PLACE_HAND, CURSOR.now.index, 0);
        CALL(Hand_SendToGrave, SPELL_PLAYER(spell), paid, 0);
    }
done:
    return (GAME_VAR(uint16_t, ADDR(Ask_RunStep)) & 0xff00) == 0;
}
