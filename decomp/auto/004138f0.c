#include "../types/std.h"

/* compares the string against a NUL-terminated C string; returns -1, 0 or 1 */
GAME_FN(0x4138f0, THISCALL, int32_t, String_CompareCStr, (String *self, const uint8_t *str)) {
    const uint8_t *data = (const uint8_t *)self->text;
    uint32_t len = self->length;
    uint32_t str_len = 0;
    while (str[str_len] != 0) str_len++;
    uint32_t shared = (len < str_len) ? len : str_len;
    for (uint32_t i = 0; i < shared; i++) {
        if (data[i] != str[i]) {
            return (data[i] < str[i]) ? -1 : 1;
        }
    }
    if (len < str_len) return -1;
    return (len != str_len) ? 1 : 0;
}
