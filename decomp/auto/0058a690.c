#include "../cards.h"

/* the lowest set bit of the answer, counted from one: which attribute was picked */
static uint32_t picked_attribute(uint32_t answer)
{
    uint32_t attribute = 1;
    if ((answer & 1) == 0) {
        uint32_t bit = 0;
        do {
            attribute++;
            bit++;
        } while ((answer & (1u << (bit & 31))) == 0);
    }
    return attribute;
}

/* Earthshaker: first the owner, then the other player pick an attribute, and every face-up
 * monster of it on either side is destroyed */
GAME_FN(0x58a690, CDECLCALL, uint16_t, Run_Earthshaker, (uint8_t *effect))
{
    /* byte 2 of the effect is the player whose card it is; byte 4 bit 2: it no longer works */
    if ((effect[4] & 4) != 0)
        return 0;

    switch (Ask_RunStep) {
    case 0x7d: {
        uint32_t attribute = picked_attribute((uint32_t)Question_Result);
        uint32_t mask = 0;
        for (int i = 0; i < 2; i++) {
            uint32_t player;
            if (i == 0)
                player = 1 - (uint32_t)(effect[2] & 1);
            else
                player = (uint32_t)(effect[2] & 1);

            uint8_t *flags = (uint8_t *)ADDR(Place_Flags) + (player & 1) * SIDE;
            for (int place = 0; place < 5; place++) {
                if (ID(flags - 6) != 0 && (*flags & 2) != 0) {
                    if ((CALL(Monster_Attribute, player, (uint32_t)place) & 0xffff) == attribute)
                        mask |= 1u << (((player << 4) + place) & 31);
                }
                flags += 0x90;
            }
        }
        CALL(Field_DestroyBy, effect, mask);
        return 0;
    }
    case 0x7e: {
        uint32_t seats = GAME_VAR(uint32_t, ADDR(Duel_Seats));
        uint32_t computer = ((seats >> 1) & 3) >> (uint32_t)(effect[2] & 1);
        if ((~computer & 1) != 0) {
            uint32_t attribute = picked_attribute((uint32_t)Question_Result);
            uint32_t attribute_text = CALL(Card_AttributeText, attribute);
            uint8_t *line = (uint8_t *)guest_frame() + 0xc;
            CALL(Format_ExpandString, line, STR(0x108, "Your opponent selected \"@2%s@0\"."), attribute_text);
            CALL(Dialog_SetText, line);
        }
        return 0x7d;
    }
    case 0x7f:
        CALL(Question_Attribute, 1 - (uint32_t)(effect[2] & 1), 1, (uint32_t)Question_Result);
        return 0x7e;
    case 0x80:
        CALL(Question_Attribute, (uint32_t)(effect[2] & 1), 2, 0xff);
        return 0x7f;
    default:
        return 0;
    }
}
