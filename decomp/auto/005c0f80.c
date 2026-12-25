#include "../types/game_file.h"

/* Works out how long a sound file is, in thousandths of a second, from its header */
GAME_FN(0x5c0f80, CDECLCALL, uint8_t, Sfx_ReadLength, (uint32_t *sound))
{
    GameFile file;
    CALL(GameFile_Construct, &file);
    const char *from = ((const char **)(uintptr_t)Sfx_LoadList)[*sound * 2];
    String name;
    name.alloc = (uint8_t)(uintptr_t)sound;
    String_Reset(&name);
    int text_length = 0;
    while (from[text_length]) text_length++;
    if ((uint8_t)CALL(String_Reserve, &name, text_length, 1)) {
        __builtin_memcpy(name.text, from, text_length);
        name.length = text_length;
        name.text[text_length] = 0;
    }
    uint32_t failed = CALL(GameFile_LoadInSearchPaths, &file, &name);
    Text_Release(name.text);
    guest_shift(16);
    const uint32_t *chunk;
    if (failed || *(chunk = (const uint32_t *)CALL(GameFile_GetData, &file)) != 0x46464952) {   /* RIFF */
        CALL(GameFile_Destruct, &file);
        return 0;
    }
    chunk += 3;   /* past "RIFF", its size and "WAVE" */
    while (*chunk != 0x20746d66)   /* fmt */
        chunk = (const uint32_t *)((const uint8_t *)chunk + chunk[1] + 8);
    int rate = chunk[4];
    while (*chunk != 0x61746164)   /* data */
        chunk = (const uint32_t *)((const uint8_t *)chunk + chunk[1] + 8);
    ((uint32_t *)Sfx_Lengths)[*sound] = (int32_t)(int64_t)((x87)(int)chunk[1] / rate * GAME_VAR(float, 0x5dda98));
    CALL(GameFile_Destruct, &file);
    return 1;
}
