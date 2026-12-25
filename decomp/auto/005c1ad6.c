#include "../decomp.h"

/* std::_Xlen: throws length_error("string too long") */
GAME_FN(0x5c1ad6, CDECLCALL, void, Xlen_5c1ad6, (void)) {
    uint32_t text[4] = { 0 }, error[7];
    CALL(RefString_Release, text, 0);
    CALL(String_AssignN, text, STR(0x5ddc50, "string too long"), CALL(strlen_5c6070, STR(0x5ddc50, "string too long")));
    CALL(Ctor_5c1b30, error, text);
    error[0] = 0x5ddc44;
    CALL(CxxThrowException_5c4fb9, error, 0x5e8f98);
}
