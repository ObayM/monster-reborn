#include "../types/exceptions.h"

/* std::_Xran: throws out_of_range("invalid string position") */
GAME_FN(0x5c1d02, CDECLCALL, void, String_ThrowOutOfRange, (void)) {
    String text = { 0 };
    LogicError error;

    CALL(String_Tidy, &text, 0);
    CALL(String_AssignN, &text, STR(0x5ddc80, "invalid string position"), CALL(Crt_StrLen, STR(0x5ddc80, "invalid string position")));
    CALL(LogicError_Construct, &error, &text);
    error.base.vtbl = ADDR(OutOfRange_Vtable);
    CALL(Crt_ThrowException, &error, ADDR(OutOfRange_ThrowInfo));
}
