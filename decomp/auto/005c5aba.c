#include "../decomp.h"

/* fopen shared: get the locked stream list, open on it, then release the lock */
GAME_FN(0x5c5aba, CDECLCALL, uint32_t, Crt_FOpenShared, (uint32_t path, uint32_t mode, uint32_t shflag)) {
    uint32_t *stream = (uint32_t *)CALL(Crt_GetStream);
    if (stream == NULL) {
        return 0;
    }
    uint32_t file = CALL(Crt_OpenStream, path, mode, shflag, stream);
    CALL(CRT_UnlockFile, stream);
    return file;
}
