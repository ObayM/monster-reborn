#include "../decomp.h"

/* std::_Xran: throws out_of_range("invalid string position") */
GAME_FN(0x5c1d02, CDECLCALL, void, String_ThrowOutOfRange, (void)) {
    uint32_t text[4] = { 0 }, error[7];
    CALL(String_Tidy, text, 0);
    CALL(String_AssignN, text, STR(0x5ddc80, "invalid string position"), CALL(Crt_StrLen, STR(0x5ddc80, "invalid string position")));
    CALL(LogicError_Construct, error, text);
    error[0] = ADDR(OutOfRange_Vtable);
    CALL(Crt_ThrowException, error, 0x5e90c0);
}
