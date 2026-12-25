#include "../decomp.h"

/* The computer wants Shallow Grave when the card it would bring back beats what it can already summon.
 * The argument is the effect being considered: its word at 0 is the card, bit 0 of the byte at 2 the player. */
GAME_FN(0x5b5490, CDECLCALL, uint32_t, Cpu_WantsShallowGrave, (uint8_t *effect))
{
    uint32_t best = 0;

    /* what the other player would get back from the graveyard */
    uint8_t byte = *(volatile uint8_t *)(effect + 2);
    uint16_t card_word = *(volatile uint16_t *)effect;
    int32_t picked = (int32_t)CALL(Cpu_PickCard, (uint32_t)(1 - (byte & 1)), (uint32_t)card_word, 0);
    if (picked >= 0) {
        uint32_t entry = CALL(Table_GetEntry);
        uint32_t id = (*(uint32_t *)entry) & 0xfff;
        uint16_t defense = (uint16_t)CALL(Card_Defense, id);
        uint16_t attack = (uint16_t)CALL(Card_Attack, id);
        best = (attack <= defense ? CALL(Card_Defense, id) : CALL(Card_Attack, id)) & 0xffff;
    }

    /* what it would have to give up for it */
    byte = *(volatile uint8_t *)(effect + 2);
    card_word = *(volatile uint16_t *)effect;
    picked = (int32_t)CALL(Cpu_PickCard, (uint32_t)(byte & 1), (uint32_t)card_word, 0);
    if (picked < 0) {
        return 0;
    }

    uint32_t entry = CALL(Table_GetEntry);
    byte = *(volatile uint8_t *)(effect + 2);
    uint32_t id = (*(uint32_t *)entry) & 0xfff;

    /* the original reuses its argument slot for the first output */
    int32_t va = (int32_t)(uintptr_t)effect, vb;
    CALL(Field_GetBestStats, (uint32_t)(1 - (byte & 1)), &va, &vb, 1);
    int32_t on_field = (va > vb) ? va : vb;
    int32_t mine = (int32_t)best;
    if (mine <= on_field) {
        mine = on_field;
    }

    uint32_t attack = CALL(Card_Attack, id);
    if ((uint16_t)attack > 0x6a4) {
        uint32_t defense = CALL(Card_Defense, id) & 0xffff;
        if ((int32_t)defense >= (int32_t)mine) {
            return 1;
        }
    }
    uint32_t frame = CALL(Card_Frame, id);
    if ((uint16_t)frame == 1) {
        return 1;
    }
    return 0;
}
