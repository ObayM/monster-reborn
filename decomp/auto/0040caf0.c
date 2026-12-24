#include "../decomp.h"

/* looks up an entry's low bits and may validate its flag via 0x570420 */
GAME_FN(0x40caf0, CDECLCALL, uint32_t, sub_40caf0_40caf0, (uint32_t index)) {
    uint32_t flag = (&GAME_VAR(uint32_t, 0xa582a4))[index];
    flag = (flag >> 12) & 1u;

    if (((GAME_VAR(uint32_t, 0xa582a0) & 0xfffeu) == 8u) &&
        (flag == ((uint32_t)(uint8_t)(~GAME_VAR(uint8_t, 0xa54e5c)) & 1u))) {
        if (CALL_CDECL(0x570420, flag, 0xfu, index) == 0) {
            return 0;
        }
    }

    return (&GAME_VAR(uint32_t, 0xa582a4))[index] & 0xfffu;
}
