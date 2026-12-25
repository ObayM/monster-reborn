#include "../decomp.h"

/* the accented letter (Latin-1) a key gives on a German, Spanish, French or Italian keyboard,
 * from the plain letter and the key's position; 0 if none */
GAME_FN(0x47a370, THISCALL, uint32_t, Keyboard_GetAccentedChar, (uint8_t *self, const uint16_t *letter, uint32_t key, uint32_t language))
{
    static const struct { uint8_t language, letter, scan, code; } keys[] = {
        { 7, 'A', 0x28, 0xc4 }, { 7, 'O', 0x27, 0xd6 }, { 7, 'U', 0x1a, 0xdc },
        { 7, 'a', 0x28, 0xe4 }, { 7, 'o', 0x27, 0xf6 }, { 7, 's', 0x0c, 0xdf },
        { 7, 'u', 0x1a, 0xfc }, { 7, 0x81, 0x29, 0xb0 },
        { 10, '!', 0x0d, 0xa1 }, { 10, '?', 0x0d, 0xbf }, { 10, 'C', 0x2b, 0xc7 },
        { 10, 'N', 0x27, 0xd1 }, { 10, 'a', 0x29, 0xaa }, { 10, 'c', 0x2b, 0xe7 },
        { 10, 'n', 0x27, 0xf1 }, { 10, 'o', 0x29, 0xba },
        { 12, 'a', 0x0b, 0xe0 }, { 12, 'c', 0x0a, 0xe7 }, { 12, 'e', 0x03, 0xe9 },
        { 12, 'e', 0x08, 0xe8 }, { 12, 'u', 0x27, 0xf9 },
        { 16, 'a', 0x28, 0xe0 }, { 16, 'c', 0x27, 0xe7 }, { 16, 'e', 0x1a, 0xe8 },
        { 16, 'i', 0x0d, 0xec }, { 16, 'o', 0x27, 0xf2 }, { 16, 'u', 0x2b, 0xf9 },
    };
    uint32_t scan = WIN32(MapVirtualKeyA, key, 0);
    if (!language) language = WIN32(GetKeyboardLayout, 0) & 0xff;
    for (uint32_t i = 0; i < sizeof keys / sizeof *keys; i++) {
        if (keys[i].language != language || keys[i].letter != *letter || keys[i].scan != scan) continue;
        /* on Italian keyboards, the accented e' keeps its grave when shift is down */
        return language == 16 && *letter == 'e' && self[0x122] ? 0xe9 : keys[i].code;
    }
    return 0;
}
