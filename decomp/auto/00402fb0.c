#include "../types/std.h"

/* builds a String holding the decimal text of a 64-bit number, with a4's low byte as its initial allocator byte */
GAME_FN(0x402fb0, CDECLCALL, uint8_t *, String_FromInt64, (uint8_t *out, uint32_t value, uint32_t value_hi, uint32_t width))
{
    String tmp;
    String *result = (String *)out;

    tmp.alloc = (uint8_t)width;
    String_Reset(&tmp);
    CALL(Int64_ToStringPadded, value, value_hi, (uint32_t)&tmp, width);

    result->alloc = tmp.alloc;
    String_Reset(result);
    CALL(String_AssignSub, out, (uint32_t)&tmp, 0, String_NoPosition);
    Text_Release(tmp.text);
    return out;
}
