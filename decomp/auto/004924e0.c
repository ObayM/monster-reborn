#include "../decomp.h"

/* Opens a path with the first raw file reader that accepts it. */
GAME_FN(0x4924e0, CDECLCALL, uint32_t, WavFile_OpenAny, (uint32_t param)) {
    uint32_t obj = CALL(WavFile_Create);
    if ((uint8_t)CALL_THIS((*(uint32_t **)obj)[1], obj, param) != 0) {
        return obj;
    }
    if (obj != 0) {
        CALL_THIS((*(uint32_t **)obj)[2], obj, 1);
    }

    obj = CALL(Mp3File_Create);
    if ((uint8_t)CALL_THIS((*(uint32_t **)obj)[1], obj, param) != 0) {
        return obj;
    }
    if (obj != 0) {
        CALL_THIS((*(uint32_t **)obj)[2], obj, 1);
    }
    return 0;
}
