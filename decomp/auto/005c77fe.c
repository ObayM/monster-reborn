#include "../decomp.h"

/* copies text (including its terminator) to text + offset using memmove */
GAME_FN(0x5c77fe, CDECLCALL, void, Str_CopyToOffset, (char *text, uint32_t offset)) {
    if (offset != 0) {
        uint32_t len = CALL(Crt_StrLen, text);
        CALL(Mem_MoveBytes, text + offset, text, len + 1);
    }
}
