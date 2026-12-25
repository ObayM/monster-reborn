#include "../types/std.h"

/* the box Mutex_Construct fills in; its last field points at the title string shown while waiting */
typedef struct WaitBox {
    uint32_t f0;                /* 0x00 */
    uint32_t f4;                /* 0x04 */
    String *title;              /* 0x08 */
} WaitBox;
_Static_assert(offsetof(WaitBox, title) == 8, "WaitBox.title");

/* Reloads the trunk but keeps which cards were already looked at. */
GAME_FN(0x47dce0, CDECLCALL, uint32_t, CardAlbum_ReloadTrunk, (void)) {
    uint16_t seen[1115];
    uint16_t *cards = &Trunk_Cards;
    WaitBox box;
    String title;
    uint32_t len;
    uint32_t ok;
    uint32_t allocbyte;
    int32_t off;

    for (off = 0; off < 1115; off++) {
        seen[off] = cards[off];
    }

    CALL(Mutex_Construct, &box);

    /* the byte of MSVC's empty std::allocator: whatever earlier calls left in that stack slot */
    allocbyte = (uint32_t)ORIG_STACK(uint8_t, 0x13);

    title.alloc = (uint8_t)allocbyte;
    title.text = NULL;
    title.length = 0;
    title.room = 0;
    box.title = &title;

    len = 0;
    while (((const char *)STR(0x5ebac4, "Yu-Gi-Oh! Power of Chaos!!"))[len] != '\0') {
        len++;
    }

    ok = CALL(String_Reserve, &title, len, 1u);
    if ((ok & 0xffu) != 0) {
        uint8_t *dst = (uint8_t *)title.text;
        const char *src = (const char *)STR(0x5ebac4, "Yu-Gi-Oh! Power of Chaos!!");
        uint32_t i;
        for (i = 0; i < len; i++) {
            dst[i] = (uint8_t)src[i];
        }
        title.length = len;
        dst[len] = 0;
    }

    CALL(Mutex_CreateAndWait, &box, allocbyte, title.text, title.length, title.room);

    CALL(Save_Reload);

    for (off = 0; off < 0x8b6; off += 2) {
        if ((seen[off >> 1] & 0x4000u) != 0) {
            cards[off >> 1] |= 0x4000u;
        }
    }

    CALL_CDECL(0x5be090);
    CALL_THIS(0x54d660, &box);
    return CALL(Mutex_Destruct, &box);
}
