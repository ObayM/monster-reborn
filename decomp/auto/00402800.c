#include "../decomp.h"

/* returns a value derived from a card field: 0 for types 0x15-0x17, 4000 for 0x18, else (field & 0x1ff) * 10 */
GAME_FN(0x402800, CDECLCALL, uint32_t, sub_402800, (uint32_t param_1)) {
    uint32_t t = CALL(Bits_Get20, param_1) & 0xffff;
    if (t >= 0x15) {
        if (t <= 0x17) {
            return 0;
        }
        if (t == 0x18) {
            return 4000;
        }
    }
    return (CALL(CardProp_Get, param_1) & 0x1ff) * 10;
}
