#include "../types/std.h"

static void Release(uint32_t text) {
    if (text != 0) {
        uint8_t *users = (uint8_t *)(uintptr_t)(text - 1);
        uint8_t count = *users;
        if (count == 0 || count == 0xff) CALL(Mem_Free, (uint32_t)(uintptr_t)users);
        else *users = (uint8_t)(count - 1);
    }
}

/* whether a's path sorts before b's */
GAME_FN(0x48e4c0, CDECLCALL, uint8_t, Module_IsPathBefore, (void *a, void *b)) {
    uint8_t *frame = (uint8_t *)guest_frame();

    String *b_path = (String *)CALL(Module_GetPath, FIELD(uint32_t, b, 4), frame + 0x1c);
    String *a_path = (String *)CALL(Module_GetPath, FIELD(uint32_t, a, 4), frame + 0x0c);

    uint32_t b_length = b_path->length;
    const uint8_t *b_text = (const uint8_t *)b_path->text;
    if (b_text == 0) b_text = (const uint8_t *)ADDR(String_Empty);
    uint32_t a_length = a_path->length;
    const uint8_t *a_text = (const uint8_t *)a_path->text;

    uint32_t common = (a_length < b_length) ? a_length : b_length;
    int32_t order;
    uint32_t i = 0;
    uint8_t equal = 1;
    for (; i < common; i++) {
        uint8_t ca = a_text[i];
        uint8_t cb = b_text[i];
        if (ca != cb) {
            order = (ca < cb) ? -1 : 1;
            equal = 0;
            break;
        }
    }
    if (equal) {
        if (a_length < b_length) order = -1;
        else order = (a_length != b_length) ? 1 : 0;
    }
    uint8_t before = (order < 0) ? 1 : 0;

    /* both strings are on our stack, a's goes first */
    String *a_out = (String *)(frame + 0x0c);
    String *b_out = (String *)(frame + 0x1c);
    Release((uint32_t)a_out->text);
    uint32_t text = (uint32_t)b_out->text;
    String_Reset(a_out);
    Release(text);

    return before;
}
