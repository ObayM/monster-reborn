#include "../types/std.h"

/* assigns src to a std::string, reusing or replacing its buffer the way the original's assign does */
static void StrAssign_4120c0(String *s, const char *src) {
    uint32_t len = 0;
    while (src[len]) len++;
    if (len > 0xfffffffd) {
        CALL(String_ThrowLengthError);
    }
    uint8_t *text = s->text;
    uint8_t users = text ? text[-1] : 0;
    int copy = 1;
    int grow = 0;
    if (text && users != 0 && users != 0xff) {
        if (len == 0) {
            text[-1] = (uint8_t)(users - 1);
            CALL(String_Tidy, s, 0);
            copy = 0;
        } else {
            grow = 1;
        }
    } else {
        if (len == 0) {
            CALL(String_Tidy, s, 1);
            copy = 0;
        } else {
            uint32_t room = s->room;
            if (room > 0x1f || room < len) {
                CALL(String_Tidy, s, 1);
                grow = 1;
            }
        }
    }
    if (!copy) return;
    if (grow) {
        CALL(String_Grow, s, len);
    }
    uint8_t *dst = s->text;
    for (uint32_t i = 0; i < len; i++) dst[i] = (uint8_t)src[i];
    s->length = len;
    dst = s->text;
    dst[len] = 0;
}

/* sets window title / class name strings and window size 800x600, style 0xca0000 */
GAME_FN(0x4120c0, STDCALL, uint32_t, App_GetWindowSettings, (uint32_t self)) {
    StrAssign_4120c0((String *)self, (const char *)STR(0x5eb6a4, "Yu-Gi-Oh! Yugi Chaos Reborn"));
    StrAssign_4120c0((String *)(self + 0x10), (const char *)STR(0x5eb7a8, "YUGIOHAPPLICATION"));
    FIELD(uint32_t, self, 0x20) = 800;
    FIELD(uint32_t, self, 0x24) = 600;
    FIELD(uint32_t, self, 0x28) = 0xca0000;
    return 0;
}
