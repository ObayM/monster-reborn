#include "../decomp.h"

/* std::_Xran: throws out_of_range("invalid string position") */
GAME_FN(0x5c1d02, CDECLCALL, void, Xran_5c1d02, (void)) {
    uint32_t text[4] = { 0 }, error[7];
    CALL_THIS(0x402850, text, 0);
    CALL_THIS(0x412b10, text, 0x5ddc80, CALL_CDECL(0x5c6070, 0x5ddc80));
    CALL_THIS(0x5c1b30, error, text);
    error[0] = 0x5ddc74;
    CALL_STD(0x5c4fb9, error, 0x5e90c0);
}
