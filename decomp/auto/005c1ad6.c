#include "../decomp.h"

/* std::_Xlen: throws length_error("string too long") */
GAME_FN(0x5c1ad6, CDECLCALL, void, String_ThrowLengthError, (void)) {
    uint32_t text[4] = { 0 }, error[7];
    CALL(String_Tidy, text, 0);
    CALL(String_AssignN, text, STR(0x5ddc50, "string too long"), CALL(Crt_StrLen, STR(0x5ddc50, "string too long")));
    CALL(LogicError_Construct, error, text);
    error[0] = ADDR(LengthError_Vtable);
    CALL(Crt_ThrowException, error, ADDR(LengthError_ThrowInfo));
}
