#include "../decomp.h"

/* works out how long a sound file is, in thousandths of a second, from its header */
struct str { uint8_t alloc; char *text; int len, room; };
GAME_FN(0x5c0f80, CDECLCALL, uint8_t, SoundLength_5c0f80, (uint32_t *sound))
{
    uint32_t file[12];
    struct str name;
    CALL_THIS(0x540e20, file);
    const char *from = GAME_VAR(const char **, 0xa53888)[*sound * 2];
    name.alloc = (uint8_t)(uintptr_t)sound;
    name.text = 0;
    name.len = name.room = 0;
    int n = 0;
    while (from[n]) n++;
    if ((uint8_t)CALL_THIS(0x402980, &name, n, 1)) { __builtin_memcpy(name.text, from, n); name.len = n; name.text[n] = 0; }
    uint32_t failed = CALL_THIS(0x543170, file, &name);
    if (name.text) {
        uint8_t *users = (uint8_t *)name.text - 1;
        if (*users && *users != 0xff) --*users; else CALL_CDECL(0x54a2d0, users);
    }
    guest_shift(16);
    const uint32_t *p;
    if (failed || *(p = (const uint32_t *)CALL_THIS(0x542220, file)) != 0x46464952) { CALL_THIS(0x540e80, file); return 0; }   /* RIFF */
    p += 3;
    while (*p != 0x20746d66) p = (const uint32_t *)((const uint8_t *)p + p[1] + 8);   /* fmt */
    int rate = p[4];
    while (*p != 0x61746164) p = (const uint32_t *)((const uint8_t *)p + p[1] + 8);   /* data */
    GAME_VAR(uint32_t *, 0xa53894)[*sound] = (int)(int64_t)((long double)(int)p[1] / rate * GAME_VAR(float, 0x5dda98));
    CALL_THIS(0x540e80, file);
    return 1;
}
