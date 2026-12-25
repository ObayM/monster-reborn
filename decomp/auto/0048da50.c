#include "../types/std.h"

/* the length of a plain text, read one byte at a time */
static uint32_t text_length(const char *text)
{
    const volatile uint8_t *p = (const volatile uint8_t *)text;
    uint32_t count = 0;
    while (p[count] != 0) {
        count++;
    }
    return count;
}

static void copy_bytes(void *dst, const void *src, uint32_t count)
{
    volatile uint8_t *d = (volatile uint8_t *)dst;
    const volatile uint8_t *s = (const volatile uint8_t *)src;
    uint32_t i;
    for (i = 0; i < count; i++) {
        d[i] = s[i];
    }
}

/* builds a font-tagged line from a player's name and text, stores it as that player's chat line and shows it in the player's balloon */
GAME_FN(0x48da50, THISCALL, void, Chat_ShowLine, (uint32_t self, uint32_t player, const char *text)) {
    String line;
    uint32_t count;
    uint32_t old_length;
    uint32_t total;
    uint32_t target;
    uint32_t shown;
    uint32_t balloon_scale;
    uint32_t balloon;
    uint32_t width;
    uint32_t text_addr;

    line.alloc = (uint8_t)player;
    CALL(String_Tidy, &line, 0);

    count = text_length((const char *)STR(0x5ec870, "<FONT color=\"#0000FF\">"));
    if ((CALL(String_Reserve, &line, count, 1) & 0xff) != 0) {
        char *dst = line.text;
        char *end;
        copy_bytes(dst, (const void *)STR(0x5ec870, "<FONT color=\"#0000FF\">"), count);
        end = line.text;
        line.length = count;
        end[count] = '\0';
    }

    {
        const char *name = (const char *)CALL(Lan_GetName, player);
        count = text_length(name);
        old_length = line.length;
        if (String_NoPosition - old_length <= count) {
            CALL(String_ThrowLengthError);
        }
        if (count != 0) {
            old_length = line.length;
            total = old_length + count;
            if ((CALL(String_Reserve, &line, total, 0) & 0xff) != 0) {
                char *dst;
                old_length = line.length;
                dst = line.text + old_length;
                copy_bytes(dst, name, count);
                CALL(String_SetLength, &line, total);
            }
        }
    }

    count = text_length((const char *)STR(0x5ec860, "</FONT><BR> "));
    old_length = line.length;
    if (String_NoPosition - old_length <= count) {
        CALL(String_ThrowLengthError);
    }
    if (count != 0) {
        old_length = line.length;
        total = old_length + count;
        if ((CALL(String_Reserve, &line, total, 0) & 0xff) != 0) {
            char *dst;
            old_length = line.length;
            dst = line.text + old_length;
            copy_bytes(dst, (const void *)STR(0x5ec860, "</FONT><BR> "), count);
            CALL(String_SetLength, &line, total);
        }
    }

    count = text_length(text);
    old_length = line.length;
    if (String_NoPosition - old_length <= count) {
        CALL(String_ThrowLengthError);
    }
    if (count != 0) {
        old_length = line.length;
        total = old_length + count;
        if ((CALL(String_Reserve, &line, total, 0) & 0xff) != 0) {
            char *dst;
            old_length = line.length;
            dst = line.text + old_length;
            copy_bytes(dst, text, count);
            CALL(String_SetLength, &line, total);
        }
    }

    target = self + 0x198 + (player << 4);
    CALL(String_AssignSub, target, &line, 0, String_NoPosition);

    shown = *(uint32_t *)(target + 4);
    if (shown == 0) {
        shown = ADDR(String_Empty);
    }

    /* balloons[player]: player * 0xc4 + 0x10 */
    balloon_scale = player + player * 2;
    balloon_scale <<= 4;
    balloon_scale += player;
    balloon = self + balloon_scale * 4 + 0x10;
    width = ((uint32_t)(-(int32_t)(player != 0)) & 0xfffffe70) + 0x1f4;

    CALL(Balloon_Show, balloon, 0x104, width, shown, 9 - player, 0);

    text_addr = (uint32_t)line.text;
    *(uint32_t *)(self + 0x1b8 + player * 4) = 0x20;

    if (text_addr != 0) {
        uint8_t *bytes = (uint8_t *)text_addr;
        uint8_t users = *(bytes - 1);
        if (users != 0 && users != 0xff) {
            *(bytes - 1) = (uint8_t)(users - 1);
        } else {
            CALL(Mem_Free, (uint32_t)(bytes - 1));
        }
    }
}
