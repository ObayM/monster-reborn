#include "../decomp.h"

/* the C runtime's __initstdio: the table of FILE pointers, with the 20 built in ones */
GAME_FN(0x5caddf, CDECLCALL, void, Stdio_Init, (void)) {
#define NSTREAM GAME_VAR(int, ADDR(Stdio_StreamCount))
#define FILES GAME_VAR(uint32_t *, ADDR(Stdio_Streams))
    if (NSTREAM == 0) NSTREAM = 512;
    else if (NSTREAM < 20) NSTREAM = 20;

    if ((FILES = (uint32_t *)CALL(Crt_Calloc, NSTREAM, 4)) == NULL) {
        NSTREAM = 20;
        if ((FILES = (uint32_t *)CALL(Crt_Calloc, 20, 4)) == NULL) CALL(Crt_FatalExit, 0x1a);
    }
    for (int i = 0; i < 20; i++) FILES[i] = 0x5f1c18 + i * 0x20;

    /* the three standard streams must not keep a handle when the lowio block never got one */
    for (int i = 0; i < 3; i++) {
        uint8_t *blocks = (uint8_t *)GAME_VAR(uint32_t, ADDR(Lowio_Blocks));
        int handle = FIELD(int, blocks, i * 0x24);
        if (handle == -1 || handle == 0) GAME_VAR(int, 0x5f1c28 + i * 0x20) = -1;
    }
}
