#include "../types/game_file.h"

/* picks a value from the first byte of Region.dat (or 1 if unavailable) and passes it mod 6 to Language_Set */
GAME_FN(0x40f510, CDECLCALL, uint32_t, Region_Init, (void)) {
    GameFile file;
    String name;
    uint8_t value = 1;
    uint32_t length = 0;
    const char *source = (const char *)STR(0x5eb640, "Region.dat");
    uint32_t result;
    uint8_t failed;

    CALL(GameFile_Construct, &file);
    while (source[length] != '\0') length++;

    String_Reset(&name);
    if ((uint8_t)CALL(String_Reserve, &name, length, 1) != 0) {
        char *text = name.text;
        uint32_t i;
        for (i = 0; i < length; i++) text[i] = source[i];
        name.length = length;
        name.text[length] = '\0';
    }

    result = CALL(GameFile_LoadInSearchPaths, &file, &name);
    failed = (result == 0);

    if (name.text != NULL) {
        char *text = name.text;
        uint8_t users = text[-1];
        if (users == 0 || users == 0xff) {
            CALL(Mem_Free, text - 1);
        } else {
            text[-1] = users - 1;
        }
    }
    name.text = NULL;
    name.length = 0;
    name.room = 0;

    if (failed) {
        uint8_t *data = (uint8_t *)CALL(GameFile_GetData, &file);
        Config_HasRegionFile = 1;
        value = data[0] >> 4;
    }
    CALL(Language_Set, value % 6);
    return CALL(GameFile_Destruct, &file);
}
