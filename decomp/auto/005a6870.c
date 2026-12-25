#include "../decomp.h"

GAME_FN(0x5a6870, CDECLCALL, uint32_t, Standby_MaskOfDispel, (uint32_t param_1))
{
    uint32_t g = Duel_ListState;

    if ((g & 0x7f00) < 0x500) {
        uint32_t side = param_1 & 1;
        uint32_t edi = param_1;

        do {
            uint32_t esi = ((g >> 8) & 0x7f) + 5;
            uint32_t ebx = (&Place_Card)[esi * 0x24 + side * 0x351] & 0xfff;

            if (CALL(Place_HasActive, edi, esi, 0x589) != 0) {
                edi = CALL(Place_AttachedTo, edi, esi) & 0xffff;

                if (edi != 0xffff) {
                    CALL(Event_ShowEffect, param_1, ebx, esi);
                    CALL(Player_TakeDamage, edi & 0xff, 500);

                    g = Duel_ListState;
                    {
                        uint32_t toggle = (((g & 0xff00) + 0x100) ^ g) & 0x7f00;
                        Duel_ListState = g ^ toggle;
                    }
                    return 0;
                }

                edi = param_1;
            }

            g = Duel_ListState;
            {
                uint32_t toggle = (((g & 0xff00) + 0x100) ^ g) & 0x7f00;
                Duel_ListState = g ^ toggle;
            }
            g = Duel_ListState;
        } while ((g & 0x7f00) < 0x500);
    }

    return 1;
}
