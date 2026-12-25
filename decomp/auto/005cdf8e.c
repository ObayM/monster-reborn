#include "../decomp.h"

/* CRT _free_osfhnd: clear the OS handle for a lowio fd, resetting std handle if needed */
GAME_FN(0x5cdf8e, CDECLCALL, int32_t, CRT_FreeOsfhnd, (uint32_t fh)) {
    if (fh < Lowio_HandleCount) {
        uint32_t *slot = &GAME_VAR(uint32_t, ADDR(Lowio_Blocks) + ((int32_t)fh >> 5) * 4);
        uint32_t off = (fh & 0x1f) * 0x24;
        uint32_t block = *slot;
        if ((FIELD(uint8_t, block + off, 4) & 1) && FIELD(int32_t, block + off, 0) != -1) {
            if (GAME_VAR(int32_t, ADDR(Crt_AppType)) == 1) {
                uint32_t stdHandle;
                int isStd = 1;
                switch (fh) {
                case 0: stdHandle = 0xfffffff6; break;   /* STD_INPUT_HANDLE */
                case 1: stdHandle = 0xfffffff5; break;   /* STD_OUTPUT_HANDLE */
                case 2: stdHandle = 0xfffffff4; break;   /* STD_ERROR_HANDLE */
                default: isStd = 0;
                }
                if (isStd) WIN32(SetStdHandle, stdHandle, 0);
            }
            FIELD(uint32_t, *slot, off) = 0xffffffff;
            return 0;
        }
    }
    *(uint32_t *)CALL(Crt_GetErrnoPtr) = 9;
    *(uint32_t *)CALL(Crt_GetDosErrnoPtr) = 0;
    return -1;
}
