#include "../types/std.h"

/* Calls the first virtual method of the object held by a shared reference, passing a copy of a string. */
GAME_FN(0x45aea0, THISCALL, uint32_t, ImageLoader_Load,
        (uint32_t self, uint32_t str_alloc, uint32_t str_text, uint32_t str_length, uint32_t str_room, uint32_t param)) {
    uint32_t source[4];
    uint32_t copy[4];
    source[0] = str_alloc;
    source[1] = str_text;
    source[2] = str_length;
    source[3] = str_room;

    CALL(String_CopyConstruct, (uint32_t)copy, (uint32_t)source);

    uint32_t *object = (uint32_t *)CALL(SharedRef_GetObject, self + 4);
    uint32_t result = CALL_THIS(*(uint32_t *)object[0], object, copy[0], copy[1], copy[2], copy[3], param);

    Text_Release((void *)source[1]);
    return result;
}
