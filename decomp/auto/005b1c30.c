#include "../decomp.h"

/* checks whether any active slot matches the given condition */
GAME_FN(0x5b1c30, CDECLCALL, uint32_t, sub_5b1c30, (uint32_t param_1)) {
    int32_t i = 0;

    if ((GAME_VAR(uint32_t, 0xa55c94) & 0x7f00u) != 0) {
        do {
            if ((&GAME_VAR(uint8_t, 0xa55c96))[i] == 0x15) {
                uint32_t loc = CALL_CDECL(0x5687d0,
                    (&GAME_VAR(uint32_t, 0xa55ca8))[i] & 0xffu);

                if (loc != 0x1000u) {
                    uint32_t obj = CALL_CDECL(0x5700f0,
                        loc & 0xffu,
                        (loc >> 8) & 0xffu,
                        loc >> 16);

                    if (((((&GAME_VAR(uint32_t, 0xa55ca8))[i] >> 8) & 1u) ^
                         (((uint32_t)*(uint8_t *)(param_1 + 2)) & 1u)) == 0) {
                        uint32_t attr = (uint32_t)*(uint16_t *)obj & 0xfffu;
                        if ((uint16_t)CALL_CDECL(0x4026c0, attr) > 4u)
                            return 1;
                    }

                    {
                        uint32_t id = CALL_CDECL(0x4022e0,
                            (uint32_t)*(uint16_t *)obj & 0xfffu) & 0xffffu;

                        if (id == 0x2fu || id == 0x23du) {
                            uint32_t bit = (*(uint32_t *)obj >> 12) & 1u;
                            uint32_t pbit =
                                (uint32_t)*(uint8_t *)(param_1 + 2) & 1u;

                            if ((bit ^ pbit) == 0)
                                return 1;
                        }
                    }
                }
            }

            i = i + 1;
        } while (i < (int32_t)((GAME_VAR(uint32_t, 0xa55c94) >> 8) & 0x7fu));
    }

    return 0;
}
