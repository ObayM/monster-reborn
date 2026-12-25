#include "../types/std.h"

static uint32_t name_length(const char *name) {
    uint32_t length = 0;
    while (name[length]) length++;
    return length;
}

static int is_name(const uint8_t *text, uint32_t length, const char *name) {
    uint32_t i;
    if (length != name_length(name)) return 0;
    for (i = 0; i < length; i++) {
        if (text[i] != (uint8_t)name[i]) return 0;
    }
    return 1;
}

/* Whether a string passed by value is one of the standard window class names. Releases its text */
GAME_FN(0x566f30, STDCALL, uint8_t, WndClass_IsStandard, (uint32_t a1, uint8_t *str, uint32_t len, uint32_t a4)) {
    uint32_t *name = STACK_ARGS(uint32_t, 0);   /* the by-value string, which the compares get as this */
    uint32_t standard;

    uint32_t differs = CALL(String_CompareSub, name, 0, name[2], STR(0x5ecf04, "BUTTON"),
                            name_length((const char *)STR(0x5ecf04, "BUTTON")));
    if (differs)
        differs = CALL(String_CompareSub, name, 0, name[2], STR(0x5ecef8, "COMBOBOX"),
                       name_length((const char *)STR(0x5ecef8, "COMBOBOX")));
    if (differs)
        differs = CALL(String_CompareSub, name, 0, name[2], STR(0x5ecef0, "EDIT"),
                       name_length((const char *)STR(0x5ecef0, "EDIT")));
    if (differs)
        differs = CALL(String_CompareSub, name, 0, name[2], STR(0x5ec95c, "LISTBOX"),
                       name_length((const char *)STR(0x5ec95c, "LISTBOX")));

    if (!differs) {
        standard = 1;
    } else {
        const uint8_t *text = (const uint8_t *)name[1];
        uint32_t length = name[2];
        standard = is_name(text, length, (const char *)STR(0x5ecee4, "MDICLIENT"))
            || is_name(text, length, (const char *)STR(0x5eced8, "SCROLLBAR"))
            || is_name(text, length, (const char *)STR(0x5eced0, "STATIC"));
    }

    Text_Release((void *)name[1]);
    return standard;
}
