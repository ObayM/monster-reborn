#include "../decomp.h"

/* std::_Xlen: throws length_error("string too long") */
GAME_FN(0x5c1ad6, CDECLCALL, void, Xlen_5c1ad6, (void)) {
    uint32_t text[4] = { 0 }, error[7];
    CALL_THIS(0x402850, text, 0);
    CALL_THIS(0x412b10, text, 0x5ddc50, CALL_CDECL(0x5c6070, 0x5ddc50));
    CALL_THIS(0x5c1b30, error, text);
    error[0] = 0x5ddc44;
    CALL_STD(0x5c4fb9, error, 0x5e8f98);
}
