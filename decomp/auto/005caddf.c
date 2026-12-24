#include "../decomp.h"

/* the C runtime's __initstdio: the table of FILE pointers, with the 20 built in ones */
GAME_FN(0x5caddf, CDECLCALL, void, InitStdio_5caddf, (void)) {
#define NSTREAM GAME_VAR(int, 0xa596e0)
#define FILES GAME_VAR(uint32_t *, 0xa586c4)
    if (NSTREAM == 0) NSTREAM = 512;
    else if (NSTREAM < 20) NSTREAM = 20;
    if ((FILES = (uint32_t *)CALL_CDECL(0x5c50f2, NSTREAM, 4)) == NULL) {
        NSTREAM = 20;
        if ((FILES = (uint32_t *)CALL_CDECL(0x5c50f2, 20, 4)) == NULL) CALL_CDECL(0x5c5f60, 0x1a);
    }
    for (int i = 0; i < 20; i++) FILES[i] = 0x5f1c18 + i * 0x20;
    for (int i = 0; i < 3; i++) {
        int handle = FIELD(int, GAME_VAR(uint32_t, 0xa585c0 + (i >> 5) * 4), (i & 0x1f) * 0x24);
        if (handle == -1 || handle == 0) GAME_VAR(int, 0x5f1c28 + i * 0x20) = -1;
    }
}
