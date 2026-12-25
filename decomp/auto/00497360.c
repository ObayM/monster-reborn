#include "../decomp.h"

/* lets go of the caller's copy of the file name string */
static void ReleaseNameText(uint8_t *text) {
    if (text) {
        uint8_t users = text[-1];
        if (users == 0 || users == 0xff) {
            CALL(Mem_Free, text - 1);
        } else {
            text[-1] = (uint8_t)(users - 1);
        }
    }
}

/* Raw or LZSS packed pixels. */
GAME_FN(0x497360, THISCALL, uint32_t, Canvas_LoadPacked,
        (uint32_t this_, uint32_t name_alloc, uint8_t *name_text, uint32_t name_length, uint32_t name_room)) {
    uint32_t workspace[0x3510];
    uint32_t *data;
    uint8_t *source;
    uint8_t *target;
    uint32_t length, i;
    uint32_t pixels;

    CALL(GameFile_Construct, workspace);
    if (CALL(GameFile_LoadInSearchPaths, workspace, STACK_ARGS(uint32_t, 0)) != 0) {
        CALL(GameFile_Destruct, workspace);
        ReleaseNameText(name_text);
        return 1;
    }
    data = (uint32_t *)CALL(GameFile_GetData, workspace);
    if (CALL(Canvas_Create, this_, data[1], data[2]) != 0) {
        CALL(GameFile_Destruct, workspace);
        ReleaseNameText(name_text);
        return 2;
    }
    if (data[3] == 0) {
        length = data[4];
        source = (uint8_t *)data + 0x18;
        target = (uint8_t *)CALL(Canvas_GetPixels, this_);
        for (i = length >> 2; i != 0; i--) {
            *(uint32_t *)target = *(uint32_t *)source;
            source += 4;
            target += 4;
        }
        for (i = length & 3; i != 0; i--) {
            *target++ = *source++;
        }
    } else {
        pixels = CALL(Canvas_GetPixels, this_);
        if (CALL(Lzss_Decompress, (uint8_t *)workspace + 0x30, (uint8_t *)data + 0x18, &pixels, data[4], 0) != 0) {
            CALL(GameFile_Destruct, workspace);
            ReleaseNameText(name_text);
            return 3;
        }
    }
    CALL(GameFile_Destruct, workspace);
    ReleaseNameText(name_text);
    return 0;
}
