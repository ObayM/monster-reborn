#include "../types/duel.h"

/* Sends the picked answer card over the network; while triggers are held it first tries which of them the card answers */
GAME_FN(0x5ba880, CDECLCALL, void, Chain_SendAnswer, (Effect *effect, uint32_t arg2, uint32_t arg3)) {
    uint32_t held = Trigger_State;
    if ((held & 0x7f00) == 0) {
        if (CALL(Effect_CanActivate, effect, arg2, arg3) == 0)
            return;
    } else {
        uint16_t *out = (uint16_t *)effect;
        int i = 0;
        if ((held >> 8 & 0x7f) == 0)
            return;
        for (;;) {
            /* Trigger_Kinds sits just past Trigger_State's own two bytes */
            effect->index = ((const uint8_t *)&Trigger_State + 2)[i];
            const uint8_t *info = (const uint8_t *)ADDR(Trigger_Places) + i * 4;
            out[8] = *(const uint16_t *)info;
            out[9] = *(const uint16_t *)(info + 2);
            if (CALL(Effect_CanActivate, effect, arg2, arg3) != 0)
                break;
            i++;
            if (!(i < (int)((Trigger_State >> 8) & 0x7f)))
                return;
        }
    }
    if (GAME_VAR(uint8_t, ADDR(Chain_AskStep)) & 0x80)   /* the answers_card bit of Chain_AskStep */
        CALL(Net_Send, 0xf056, effect, 0x14);
    else
        CALL(Net_Send, 0xf053, effect, 0x14);
}
