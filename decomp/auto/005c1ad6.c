#include "../types/exceptions.h"

GAME_FN(0x5c1ad6, CDECLCALL, void, String_ThrowLengthError, (void)) {
    String message = {0};
    CALL(String_Tidy, &message, 0);
    CALL(String_AssignN, &message, STR(0x5ddc50, "string too long"), CALL(Crt_StrLen, STR(0x5ddc50, "string too long")));
    LogicError error;
    CALL(LogicError_Construct, &error, &message);
    error.base.vtbl = ADDR(LengthError_Vtable);
    CALL(Crt_ThrowException, &error, 0x5e8f98);
}
