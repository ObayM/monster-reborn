#include "../decomp.h"

/* periodic tick step: in state 0 runs registered callbacks, probes the current slot and clears a slot flag,
   then advances the low 7-bit state counter; in state 1 clears bit 0x4000 if a check returns false */
GAME_FN(0x406060, CDECLCALL, void, Command_ShuffleHand, (void)) {
    uint32_t v0 = Event_Current;
    uint32_t v4 = Event_Arg2;
    uint32_t esi = (v0 & 0xffff) >> 15;                          /* 0 or 1 */
    uint32_t edi = ((v4 & 0xffff) << 16) | (v0 >> 16);
    uint32_t state = Command_State & 0x7f;

    if (state == 0) {
        uint32_t base = (uint32_t)DuelField_Instance;
        uint32_t it = *(uint32_t *)(base + 0x132c);
        uint32_t end = *(uint32_t *)(base + 0x1330);
        while (it != end) {
            uint32_t obj = *(uint32_t *)(it + 4);
            uint32_t vtbl = *(uint32_t *)obj;
            if ((CALL_THIS(*(uint32_t *)(vtbl + 4), obj) & 0xff) != 0)
                return;
            end = *(uint32_t *)(base + 0x1330);
            it += 0x10;
        }
        CALL(Rand_SetSeed, edi);
        if (CALL(Hand_Shuffle, esi) != 0) {
            uint32_t off = (esi & 1) * 0xd44;
            if (*(uint8_t *)(ADDR(Player_HandCount) + off) != 0) {
                uint32_t i = 0;
                do {
                    uint32_t e = CALL(CardViews_Get, esi, 0xb, i);
                    if (e != 0) {
                        *(uint32_t *)(e + 0x18) = 5;
                        *(uint32_t *)(e + 0x1c) = 0x200;
                    }
                    i++;
                } while ((int32_t)i < (int32_t)(uint32_t)*(uint8_t *)(ADDR(Player_HandCount) + off));
            }
        }
        {
            uint32_t off = (esi & 1) * 0xd44;
            uint32_t *p = (uint32_t *)(ADDR(Player_State) + off);
            *p &= ~0x10u;
        }
        {
            uint32_t eax = Command_State;
            uint32_t edx = ((eax + 1) ^ eax) & 0x7f;
            Command_State = eax ^ edx;
        }
    } else if (state == 1) {
        if ((CALL(CardViews_AnyMoving, Duel_CardViews) & 0xff) == 0) {
            Command_State &= ~0x4000u;
        }
    }
}
