#include "../types/std.h"

/* fills a string object with a freshly generated temp file name */
GAME_FN(0x5411b0, CDECLCALL, uint32_t, Path_MakeTempName, (String *self))
{
    char path[260];
    char name[260];

    if (WIN32(GetTempPathA, 0x104u, path) == 0)
        return 2;
    if (WIN32(GetTempFileNameA, path, STR(0x5eca44, "YNE"), 0u, name) == 0)
        return 2;

    uint32_t n = 0;
    while (name[n] != '\0')
        n++;

    if (n > 0xfffffffdu)
        CALL(String_ThrowLengthError);

    uint8_t *users = (uint8_t *)self->text - 1;
    if (self->text != NULL && users[0] != 0 && users[0] != 0xff) {
        if (n == 0) {
            --*users;
            String_Reset(self);
            return 0;
        }
        CALL(String_Grow, self, n);
    } else {
        if (n == 0) {
            CALL(String_Tidy, self, 1);
            return 0;
        }
        if (self->room > 0x1fu || self->room < n) {
            CALL(String_Tidy, self, 1);
            CALL(String_Grow, self, n);
        }
    }

    char *dst = self->text;
    for (uint32_t i = 0; i < n; i++)
        dst[i] = name[i];
    self->length = n;
    self->text[n] = '\0';
    return 0;
}
