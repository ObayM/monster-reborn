#include "../decomp.h"

/* Opens path with a fresh reader of one kind; a reader that declines the path deletes itself. */
static uint32_t open_with_or_delete(uint32_t reader, uint32_t path)
{
    if ((uint8_t)CALL_THIS((*(uint32_t **)reader)[1], reader, path) != 0)
        return reader;
    if (reader != 0)
        CALL_THIS((*(uint32_t **)reader)[2], reader, 1);
    return 0;
}

/* Opens a path with the first raw file reader that accepts it: WavFile, then Mp3File. */
GAME_FN(0x4924e0, CDECLCALL, uint32_t, WavFile_OpenAny, (uint32_t path)) {
    uint32_t reader = open_with_or_delete(CALL(WavFile_Create), path);
    if (reader != 0)
        return reader;
    return open_with_or_delete(CALL(Mp3File_Create), path);
}
