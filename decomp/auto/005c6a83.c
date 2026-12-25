#include "../decomp.h"

/* exception filter: a C++ exception that is thrown again */
GAME_FN(0x5c6a83, CDECLCALL, uint32_t, Exception_RethrowFilter, (uint32_t **info)) {
    uint32_t *rec = *info;
    /* 0xe06d7363 is the MSVC C++ exception code, magic 3 / 0x19930520 mark a pure rethrow */
    return rec[0] == 0xe06d7363 && rec[4] == 3 && rec[5] == 0x19930520 && !rec[7];
}
