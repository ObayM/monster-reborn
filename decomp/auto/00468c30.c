#include "../pictures.h"

/* a letter was typed in the deck editor: goes to the next card whose name starts with what's been typed, and puts the pointer there */
struct str { uint8_t alloc; char *text; int len, room; };
struct vec { uint32_t alloc; uint8_t *begin, *end, *room; };
static int len(const char *s) { int n = 0; while (s[n]) n++; return n; }
static int find(uint8_t *self, int which, struct str *start, int from)
{
    uint32_t *copy = (uint32_t *)(guest_frame() - 20);   /* a string passed by value */
    guest_shift(-20);
    CALL(Str_CopyCtor, copy, start);
    guest_shift(20);
    return CALL(FindMatchIndex_4630b0, self + 0x8f4 + which * 0x1c, copy[0], copy[1], copy[2], copy[3], from);
}
GAME_FN(0x468c30, THISCALL, void, TypeAhead_468c30, (uint8_t *self))
{
#define POINTER GAME_VAR(uint32_t, Pointer_Object)
    struct str start;
    const char *typed = (const char *)0x5f3298;
    int which, at, w, h, i;
    start.alloc = ORIG_STACK(uint8_t, 0x13);
    CALL(RefString_Release, &start, 0);
    uint8_t *input = GAME_VAR(uint8_t *, 0x5f33c0);
    if (FIELD(int, input, 0x11c) == 2) {
        CALL(String_AssignN, &start, input + 0x114, len((char *)input + 0x114));
        CALL(String_AppendN, &start, typed, len(typed));
    } else CALL(String_AssignN, &start, typed, len(typed));
    if (start.text) CALL(sub_44ee30, &start);
    uint8_t *card;
    if (CALL(sub_5c431d, start.text ? *start.text : GAME_VAR(char, String_Empty)) || !(card = (uint8_t *)CALL(sub_469080, self, &which, &at))) {
        CALL(RefString_Release, &start, 1);
        return;
    }
    struct vec *cards = (struct vec *)(self + 0x20 + which * 0x10);
    struct vec *shown = which == 3 ? (struct vec *)(self + 0xe0) : cards;   /* the box of all cards shows a sorted list */
    int top = which == 3 ? GAME_VAR(int, 0x5ebf10) : 0, count = shown->begin ? (shown->end - shown->begin) >> 4 : 0;
    at += top;
    at = find(self, which, &start, at + 1 >= count ? 0 : at + 1);
    if (at == -1) goto done;
    if (which != 3) {
        card = FIELD(uint8_t *, cards->begin, at * 16 + 4);
        if (!card) goto done;
        int x = FIELD(int, card, 0x54), y = FIELD(int, card, 0x58);
        uint32_t pic;
        if (FIELD(int, card, 0x74) > 0x7f) pic = CALL(sub_417f40, PICTURES, FIELD(uint32_t, card, 0x14));
        else { i = 0; pic = picture((void *)PICTURES, &i); }
        PICTURE_SIZE(pic, &w, &h);
        CALL(sub_47fcb0, POINTER, x - w / 2 + 2, h / 2 + y - 2);
    } else {
        int scroll = -1;
        if (at > top + 9) { scroll = at - 9; card = FIELD(uint8_t *, cards->begin, 0x94); at = 9; }
        else if (at < top) { scroll = at; card = FIELD(uint8_t *, cards->begin, 4); at = 0; }
        else at -= top;
        if (scroll != -1) FIELD(int, GAME_VAR(uint32_t, 0x5f33b4), 0x64) = scroll;
        PICTURE_SIZE(CALL(sub_417f40, PICTURES, FIELD(int, card, 0x74) > 0x7f ? FIELD(uint32_t, card, 0x14) : 0), &w, &h);
        CALL(sub_47fcb0, POINTER, GAME_VAR(int, 0x5f33a8) + GAME_VAR(int, 0x5db690) + 20, GAME_VAR(int, 0x5db694) + at * 55 + 28);
    }
    if (which == 3) { FIELD(int, self, 4) = 2; FIELD(int, self, 0x10) = at; }
    else { FIELD(int, self, 4) = 1; FIELD(int, self, 0xc) = at; FIELD(int, self, 0x1c) = which; }
done:
    if (start.text) {
        uint8_t *users = (uint8_t *)start.text - 1;
        if (*users && *users != 0xff) --*users; else CALL(Mem_Free, users);
    }
}
