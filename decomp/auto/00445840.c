#include "../decomp.h"

/* logs every card the player owns into the trunk while holding the save mutex, then records the dry count */
typedef struct SaveCtx SaveCtx;
struct SaveCtx {
    uint8_t pad00[0x1c];   /* 0x00 */
    int32_t count;         /* 0x1c */
    uint8_t cards[6][4];   /* 0x20  the card in the low half of each entry */
    uint8_t dry_count;     /* 0x38 */
};
_Static_assert(offsetof(SaveCtx, count) == 0x1c && offsetof(SaveCtx, dry_count) == 0x38, "SaveCtx");

/* the std::string MSVC builds on the stack, its padding byte included */
typedef struct StackString StackString;
struct StackString {
    uint8_t alloc;         /* 0x00 */
    uint8_t pad[3];        /* 0x01 */
    char *text;            /* 0x04 */
    uint32_t length;       /* 0x08 */
    uint32_t room;         /* 0x0c */
};
_Static_assert(sizeof(StackString) == 0x10, "StackString");

GAME_FN(0x445840, THISCALL, uint32_t, Prize_SaveCards, (SaveCtx *self)) {
    uint32_t mutex[2];
    StackString title;
    const uint8_t *text = (const uint8_t *)STR(0x5ebac4, "Yu-Gi-Oh! Power of Chaos!!");
    uint32_t len = 0;
    uint32_t i;

    CALL(Mutex_Construct, mutex);

    while (text[len] != 0) len++;

    title.alloc = ORIG_STACK(uint8_t, 0x13);
    title.pad[0] = 0;
    title.pad[1] = 0;
    title.pad[2] = 0;
    title.text = NULL;
    title.length = 0;
    title.room = 0;

    if ((uint8_t)CALL(String_Reserve, &title, len, 1) != 0) {
        uint8_t *dst = (uint8_t *)title.text;
        for (i = 0; i < len; i++) dst[i] = text[i];
        title.length = len;
        dst[len] = 0;
    }

    CALL(Mutex_CreateAndWait, mutex, title.alloc, (uint32_t)title.text, title.length, title.room);

    CALL(Save_Reload);

    int32_t count = self->count;
    for (i = 0; (int32_t)i < count; i++) {
        uint16_t card = *(const uint16_t *)self->cards[i];
        CALL(Trunk_AddCard, ((uint32_t)count & 0xffff0000u) | card);
        count = self->count;
    }

    Prize_DryCount = self->dry_count;
    CALL_CDECL(0x5be090);
    CALL_THIS(0x54d660, mutex);
    return CALL(Mutex_Destruct, mutex);
}
