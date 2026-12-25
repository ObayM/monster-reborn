#include "../types/list_screen.h"

/* builds dst from the folder, a fixed text and the text pointer at 0x2c4 */
GAME_FN(0x448220, THISCALL, uint32_t, ListScreen_GetFilePath, (ListScreen *self, String *dst)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    const char *suffix = FIELD(char *, self, 0x2c4);

    FIELD(uint32_t, frame, 4) = 0;
    if (!suffix) suffix = (const char *)ADDR(String_Empty);

    uint32_t temp = CALL(String_ConcatCStr, frame + 8, &self->folder, (const char *)ADDR(Path_Separator));
    CALL(String_ConcatCStr, dst, temp, suffix);

    /* let go of the temporary string's text, written out so it compiles like the original */
    uint8_t *text = FIELD(char *, frame, 0xc);
    if (text) {
        uint8_t *users = text - 1;
        uint8_t count = *users;
        if (count != 0 && count != 0xff) {
            *users = count - 1;
            return (uint32_t)dst;
        }
        CALL(Mem_Free, users);
    }

    return (uint32_t)dst;
}
