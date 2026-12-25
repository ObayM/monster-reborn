#include "../decomp.h"

/* _itoa: lets the unsigned worker handle the digits, only the sign for radix 10 is ours */
GAME_FN(0x5c4e3b, CDECLCALL, uint32_t, Crt_IntToString, (int32_t value, uint32_t buf, int32_t radix)) {
    uint32_t negative = radix == 10 && value < 0;
    CALL(Crt_UintToString, value, buf, radix, negative);
    return buf;
}
