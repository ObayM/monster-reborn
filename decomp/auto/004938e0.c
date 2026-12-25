#include "../types/std.h"

static uint32_t StrLen_4938e0(const char *text)
{
    uint32_t length = 0;
    while (text[length] != '\0') {
        length++;
    }
    return length;
}

static void CopyBytes_4938e0(uint8_t *dst, const uint8_t *src, uint32_t count)
{
    uint32_t i;
    for (i = 0; i < count; i++) {
        dst[i] = src[i];
    }
}

/* assign a literal: share the old buffer, reuse it, or grow a new one */
static void AssignLiteral_4938e0(String *s, const char *lit)
{
    uint32_t count = StrLen_4938e0(lit);
    uint32_t room;
    uint8_t *buffer;
    uint8_t users;

    if (count > 0xfffffffdU) {
        CALL(String_ThrowLengthError);
    }

    buffer = s->text;
    if (buffer != NULL) {
        users = buffer[-1];
        if (users != 0 && users != 0xff) {
            if (count != 0) {
                goto grow;
            }
            buffer[-1] = (uint8_t)(users - 1);
            CALL(String_Tidy, s, 0);
            return;
        }
    }

    if (count == 0) {
        CALL(String_Tidy, s, 1);
        return;
    }

    room = s->room;
    if (room > 0x1f || room < count) {
        CALL(String_Tidy, s, 1);
        goto grow;
    }
    goto copy;

grow:
    CALL(String_Grow, s, count);

copy:
    buffer = s->text;
    CopyBytes_4938e0(buffer, (const uint8_t *)lit, count);
    s->length = count;
    buffer = s->text;
    buffer[count] = '\0';
}

/* Caption, class name, 640 by 480 and window style. */
GAME_FN(0x4938e0, STDCALL, uint32_t, WinApp_GetDefaultSettings, (uint8_t *obj))
{
    AssignLiteral_4938e0((String *)obj, (const char *)STR(0x5ec954, "CAPTION"));
    AssignLiteral_4938e0((String *)(obj + 0x10), (const char *)STR(0x5ec948, "CLASSNAME"));
    FIELD(uint32_t, obj, 0x20) = 640;
    FIELD(uint32_t, obj, 0x24) = 480;
    FIELD(uint32_t, obj, 0x28) = 0xca0000;
    return 0;
}
