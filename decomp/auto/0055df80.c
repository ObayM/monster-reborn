#include "../decomp.h"

/* Word access to the string temporary (0x00 alloc, 0x04 text, 0x08 length, 0x0c room).
 * The volatile keeps every read and write at the place the original has it. */
static uint32_t Temp_Word_Read(const uint32_t *obj, uint32_t off) {
    return *(const volatile uint32_t *)((const uint8_t *)obj + off);
}

static void Temp_Word_Write(uint32_t *obj, uint32_t off, uint32_t val) {
    *(volatile uint32_t *)((uint8_t *)obj + off) = val;
}

/* Builds a std::string temporary from src and passes it by value to the sound list's Load method. */
GAME_FN(0x55df80, THISCALL, uint32_t, Sound_LoadByName, (uint32_t *self, uint8_t *src)) {
    /* src and self sit in argument slots that every string call may disturb, so they are
     * kept in memory and re-read from there each time, as the original does */
    uint32_t obj[4];
    uint8_t *volatile src_slot = src;
    uint32_t *volatile self_slot = self;
    uint8_t *scan;
    uint8_t *text;
    uint8_t *dst;
    uint8_t *from;
    uint32_t remaining;
    uint32_t len;
    uint32_t room;
    uint32_t words;
    uint32_t rest;
    uint32_t i;
    uint32_t offset;
    uint32_t word;
    uint32_t vtbl;
    uint32_t *vtable;
    uint32_t *owner;
    uint8_t ch;

    obj[0] = 0;
    obj[1] = 0;
    obj[2] = 0;
    obj[3] = 0;
    Temp_Word_Write(obj, 0, 0);
    Temp_Word_Write(obj, 4, 0);
    Temp_Word_Write(obj, 8, 0);
    Temp_Word_Write(obj, 12, 0);
    /* the empty allocator byte ends up holding the low byte of src */
    *((volatile uint8_t *)obj + 0) = (uint8_t)(uint32_t)src_slot;

    /* counted scan for the terminating zero, the way strlen counts */
    remaining = 0xffffffffu;
    scan = src_slot;
    for (;;) {
        if (remaining == 0) break;
        remaining--;
        ch = *scan++;
        if (ch == 0) break;
    }
    len = (~remaining) - 1u;

    if (len > 0xfffffffdU) {
        CALL(String_ThrowLengthError);
    }

    text = (uint8_t *)Temp_Word_Read(obj, 4);
    if (text != 0) {
        ch = *(text - 1);
        if (ch != 0 && ch != 0xff) {
            if (len != 0) goto L_alloc_copy;
            ch = (uint8_t)(ch - 1);
            *(text - 1) = ch;
            CALL(String_Tidy, obj, 0u);
            goto L_notify;
        }
    }

    if (len == 0) {
        CALL(String_Tidy, obj, 1u);
        goto L_notify;
    }

    room = Temp_Word_Read(obj, 12);
    if (room > 0x1fu || room < len) {
        CALL(String_Tidy, obj, 1u);
        goto L_alloc_copy;
    }
    goto L_copy;

L_alloc_copy:
    CALL(String_Grow, obj, len);

L_copy:
    dst = (uint8_t *)Temp_Word_Read(obj, 4);
    from = src_slot;
    words = len >> 2;
    for (i = 0; i < words; i++) {
        offset = i << 2;
        word = (uint32_t)from[offset]
             | ((uint32_t)from[offset + 1] << 8)
             | ((uint32_t)from[offset + 2] << 16)
             | ((uint32_t)from[offset + 3] << 24);
        dst[offset] = (uint8_t)word;
        dst[offset + 1] = (uint8_t)(word >> 8);
        dst[offset + 2] = (uint8_t)(word >> 16);
        dst[offset + 3] = (uint8_t)(word >> 24);
    }
    rest = len & 3u;
    for (i = 0; i < rest; i++) {
        dst[(len & ~3u) + i] = from[(len & ~3u) + i];
    }
    Temp_Word_Write(obj, 8, len);
    dst[len] = 0;

L_notify:
    owner = self_slot;
    vtbl = *(volatile uint32_t *)owner;
    vtable = (uint32_t *)vtbl;
    return CALL_THIS(vtable[0x11], owner,
        Temp_Word_Read(obj, 0),
        Temp_Word_Read(obj, 4),
        Temp_Word_Read(obj, 8),
        Temp_Word_Read(obj, 12));
}
