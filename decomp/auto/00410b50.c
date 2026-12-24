#include "../pictures.h"

typedef struct { uint8_t alloc, pad[3]; char *ptr; uint32_t len, res; } Str_410b50;
/* a shared pointer: everyone holding the same object is linked in a ring, the last one frees it */
typedef struct Node_410b50 { uint32_t vt, obj; struct Node_410b50 *next, *prev; } Node_410b50;
typedef struct { uint32_t first, last, next, map; } Iter_410b50;

/* builds a string from a C string where a call takes it by value */
#define TEXT(w, s, byte) CALL_THIS(0x40e960, w, s, byte)
#define W(a) (a)[0], (a)[1], (a)[2], (a)[3]

static void unlink_410b50(Node_410b50 *n)
{
    n->next->prev = n->prev;
    n->prev->next = n->next;
}

/* the whole game: finds the save folder, plays the sound test, sets up the screen and runs the frame loop
 * until the window closes, then takes everything down */
GAME_FN(0x410b50, THISCALL, void, RunGame_410b50, (uint8_t *self))
{
    if (CALL_THIS(0x45ca80, GAME_VAR(uint32_t, 0x5f32f0))) return;
    uint8_t byte12 = ORIG_STACK(uint8_t, 0x12), byte13 = ORIG_STACK(uint8_t, 0x13);
    Str_410b50 dir;
    dir.alloc = byte13;
    CALL_THIS(0x402850, &dir, 0);
    {
        uint32_t key[4], section[4];
        TEXT(key, 0x5eb728, &byte13);
        TEXT(section, 0x5eb720, &byte12);
        if (CALL_THIS(0x482810, CALL_THIS(0x4117c0, self), W(section), W(key), &dir, 0x100)) {
            uint32_t key2[4], section2[4];
            TEXT(key2, 0x5eb714, &byte12);
            TEXT(section2, 0x5eb720, &byte13);
            if (CALL_THIS(0x482810, CALL_THIS(0x4117c0, self), W(section2), W(key2), &dir, 0x100)) {
                Str_410b50 found;
                uint32_t got = CALL_CDECL(0x5412d0, &found);
                CALL_THIS(0x403f40, &dir, got, 0, GAME_VAR(uint32_t, 0x5da354));
                CALL_THIS(0x402850, &found, 1);
            }
            CALL_CDECL(0x5416d0, &dir);
            CALL_THIS(0x4028a0, &dir, 0x5eb6f4, __builtin_strlen((char *)0x5eb6f4));
            uint32_t value[4], key3[4], section3[4];
            *(uint8_t *)value = dir.alloc;
            CALL_THIS(0x402850, value, 0);
            CALL_THIS(0x403f40, value, &dir, 0, GAME_VAR(uint32_t, 0x5da354));
            TEXT(key3, 0x5eb728, &byte12);
            TEXT(section3, 0x5eb720, &byte13);
            CALL_THIS(0x482540, CALL_THIS(0x4117c0, self), W(section3), W(key3), W(value));
        }
    }
    {
        Str_410b50 path, name;
        CALL_CDECL(0x404300, &path, &dir, 0x5eb6e8);
        const char *text = path.ptr ? path.ptr : (char *)0x5da40c;
        name.alloc = byte12;
        CALL_THIS(0x402850, &name, 0);
        CALL_THIS(0x412b10, &name, text, __builtin_strlen(text));
        uint8_t *config = (uint8_t *)GAME_VAR(uint32_t, 0x5f33fc);
        if (CALL_THIS(0x4138f0, &name, 0x5f23d4)) {
            CALL_THIS(0x403f40, config + 0x34, &name, 0, GAME_VAR(uint32_t, 0x5da354));
            if (CALL_THIS(0x483440, config)) config[0x30] = 1;
        }
        CALL_THIS(0x402850, &name, 1);

        if (FIELD(uint8_t, GAME_VAR(uint32_t, 0x5f33fc), 0x30) || !CALL_CDECL(0x5be0c0)) {
            CALL_STD(GAME_VAR(uint32_t, 0x5da1e4), dir.ptr ? dir.ptr : (char *)0x5da40c, 0);
            CALL_CDECL(0x5be160);
            CALL_CDECL(0x5bdc50);
            CALL_CDECL(0x5bea80);
            uint32_t file[4];
            *(uint8_t *)file = byte12;
            CALL_THIS(0x402850, file, 0);
            CALL_THIS(0x412b10, file, 0x5eb6dc, __builtin_strlen((char *)0x5eb6dc));
            CALL_THIS(0x44a830, CALL_THIS(0x4117d0, self), 0, W(file));
        }
        uint32_t file[4];
        *(uint8_t *)file = byte12;
        CALL_THIS(0x402850, file, 0);
        CALL_THIS(0x412b10, file, 0x5eb6dc, __builtin_strlen((char *)0x5eb6dc));
        CALL_THIS(0x44aa00, CALL_THIS(0x4117d0, self), W(file));
        CALL_CDECL(0x5be090);
        CALL_THIS(0x402850, &path, 1);
    }
    CALL_THIS(0x402850, &dir, 1);
    CALL_CDECL(0x40f510);
    int language = GAME_VAR(int, 0x5eb614);
    if (language < 0) language = (uint16_t)CALL_CDECL(0x5be130);
    CALL_CDECL(0x47b520, language);

    uint32_t cursor[4];
    *(uint8_t *)cursor = byte12;
    CALL_THIS(0x402850, cursor, 0);
    CALL_THIS(0x412b10, cursor, 0x5eb6c0, __builtin_strlen((char *)0x5eb6c0));
    if (CALL_THIS(VIRTUAL(self + 0x2e4, 0), self + 0x2e4, W(cursor))) {
        CALL_THIS(0x566d00, CALL_CDECL(0x494680) + 0x14, 0);
        CALL_STD(GAME_VAR(uint32_t, 0x5da2b8), FIELD(uint32_t, FIELD(uint32_t, self, 4), 0x1c), 0x5eb694, 0x5eb6a4, 0);
        return;
    }
    if (!GAME_VAR(uint8_t, 0x5f2fbc) && GAME_VAR(uint16_t, 0xa53cc6) && !CALL_THIS(0x4109b0, self)) {
        CALL_THIS(0x566d00, CALL_CDECL(0x494680) + 0x14, 0);
        CALL_STD(GAME_VAR(uint32_t, 0x5da2b8), FIELD(uint32_t, FIELD(uint32_t, self, 4), 0x1c), 0x5eb684, 0x5eb6a4, 0);
        CALL_THIS(0x566d00, CALL_CDECL(0x494680) + 0x14, 1);
    }
    CALL_CDECL(0x5c0390, GAME_VAR(uint16_t, 0xa53cc6) >> 4);
    CALL_CDECL(0x547ce0, 0x80000100);
    int full = GAME_VAR(int, 0x5eb610);
    if (full < 0) {
        full = GAME_VAR(uint32_t, 0xa53cc8) & 0xffff;
        GAME_VAR(int, 0x5eb610) = full;
    }
    GAME_VAR(uint16_t, 0xa53cc8) = full;
    CALL_THIS(0x4a8cd0, self + 0xc, full != 0, 800, 600, full);
    CALL_THIS(0x47f970, self + 0x240, GAME_VAR(uint32_t, 0x5eb610));
    FIELD(uint8_t, FIELD(uint32_t, self, 4), 0x85) = 1;
    CALL_THIS(0x55c0e0, 0x5f25e8, CALL_STD(GAME_VAR(uint32_t, 0x5da1e8)));
    uint32_t *link = (uint32_t *)CALL_CDECL(0x54a1d0, 8);
    if (link) {
        link[1] = (uint32_t)self;
        link[0] = 0x5da6a8;
    }

    /* the game keeps pointers to these three, so they stay where the original has them */
    uint8_t *stage = (uint8_t *)guest_frame() + 0x60, *clock = (uint8_t *)guest_frame() + 0x110;
    Node_410b50 *held = (Node_410b50 *)(guest_frame() + 0x1c);
    /* the node passed by value points at itself, where the call puts it */
    uint32_t passed = guest_frame() - 16;
    CALL_THIS(0x55c4a0, stage, 0x5da670, link, passed, passed);
    FIELD(uint32_t, stage, 0x18) = 0;
    FIELD(uint32_t, stage, 0x14) = 1;
    CALL_THIS(0x411610, CALL_THIS(0x4117b0, self), 0x5da680, stage, 0, 0);
    CALL_CDECL(0x558bc0);
    CALL_THIS(0x5456d0, clock);
    CALL_THIS(0x5456e0, clock, GAME_VAR(uint32_t, 0x5eb618));

    held->obj = 0;
    held->vt = 0x5da6a0;
    held->prev = 0;
    held->next = 0;
    if (GAME_VAR(uint8_t, 0x5f2fbe)) {
        uint8_t *shown = (uint8_t *)CALL_CDECL(0x54a1d0, 0x60);
        if (shown) {
            CALL_THIS(0x5492a0, shown);
            uint8_t *label = shown + 0x10;
            CALL_THIS(0x544940, label);
            FIELD(void *, shown, 0x5c) = clock;
            FIELD(uint32_t, shown, 0) = 0x5da68c;
            CALL_THIS(0x544b40, label, 0x101010);
            CALL_THIS(0x5451e0, label, 1, 1);
        }
        CALL_THIS(VIRTUAL(held, 4), held);
        if (shown) {
            held->obj = (uint32_t)shown;
            held->next = held;
            held->prev = held;
        }
    }
    if ((uint8_t)CALL_THIS(0x4a8d40, self + 0xc)) CALL_STD(GAME_VAR(uint32_t, 0x5da1ec), 400);

    while ((uint8_t)CALL_THIS(0x493d50, FIELD(uint32_t, self, 4))) {
        CALL_THIS(0x479af0, self + 0x410);
        CALL_THIS(VIRTUAL(self + 0x248, 0x3c), self + 0x248);
        CALL_THIS(0x47fd20, self + 0x27c, 1);
        uint32_t found, it = *(uint32_t *)CALL_THIS(0x4128d0, 0x5f3328, &found);
        while (it != GAME_VAR(uint32_t, 0x5f332c)) {
            uint8_t *group = (uint8_t *)FIELD(uint32_t, it, 0xc);
            for (uint32_t p = FIELD(uint32_t, group, 8); p != FIELD(uint32_t, group, 0xc);)
                if (!FIELD(uint8_t, FIELD(uint32_t, p, 4), 4)) p = CALL_THIS(0x412590, group + 4, p);
                else p += 0x10;
            CALL_THIS(0x412a60, &it);
        }
        CALL_THIS(0x47a790, self + 0xe0c);
        uint8_t *view = self + 0x38c, *screen = self + 0x12c;
        uint32_t scene = FIELD(uint32_t, self, 0x400);
        if ((uint8_t)CALL_THIS(VIRTUAL(scene, 0x28), scene)) {
            scene = FIELD(uint32_t, view, 0x74);
            if (CALL_THIS(VIRTUAL(scene, 0x18), scene, screen)) break;
        } else {
            int draw = 1;
            if (!view[0x44] || view[0x80]) {
                scene = FIELD(uint32_t, view, 0x74);
                if (CALL_THIS(VIRTUAL(scene, 0x18), scene, screen)) break;
                if (!view[0x44] || view[0x80]) draw = 0;
                else if (view[0x45]) {
                    uint32_t back = CALL_THIS(0x411750, view, 2);
                    CALL_THIS(VIRTUAL(back, 0xc), back, screen, 0, 0, 0, 0, 0);
                    view[0x45] = 0;
                }
            }
            if (draw) {
                CALL_THIS(VIRTUAL(screen, 0xc), screen, FIELD(uint32_t, view, 0x18), 0, 0, 0, 0, 0);
                CALL_CDECL(0x54dc50, FIELD(uint32_t, view, 0x6c), screen, FIELD(uint32_t, view, 0x28), 0, 0, FIELD(uint32_t, view, 0x4c), 0, 0xff, 0);
                CALL_THIS(0x55c370, view + 0x48);
                if (view[0x60]) view[0x44] = 0;
            }
        }
        CALL_CDECL(0x5c0340);
        CALL_THIS(VIRTUAL(self + 0xc, 4), self + 0xc, 0, 1);
        CALL_THIS(0x545780, clock);
        GAME_VAR(uint32_t, 0x5f2fb4)++;
    }

    held->vt = 0x5da6a0;
    if (held->next) {
        if (held->next != held) unlink_410b50(held);
        else if (held->obj) CALL_THIS(VIRTUAL(held->obj, 0xc), held->obj, 1);
        held->prev = 0;
        held->next = 0;
    }
    held->obj = 0;
    held->vt = 0x5da448;
    CALL_THIS(0x5be820, clock);

    /* the queue of the stage: destroy what is left in it */
    Iter_410b50 *head = (Iter_410b50 *)(stage + 0x34), *tail = head + 1;
    while (FIELD(uint32_t, stage, 0x5c)) {
        uint32_t item = head->next;
        head->next = item + 0x14;
        CALL_THIS(0x412340, item);
        if (--FIELD(uint32_t, stage, 0x5c) && head->next != head->last) continue;
        uint32_t *slot = (uint32_t *)head->map;
        head->map += 4;
        CALL_CDECL(0x54a2d0, *slot);
        Iter_410b50 it;
        if (!FIELD(uint32_t, stage, 0x5c)) {
            CALL_THIS(0x4137b0, &it);
            *head = it;
            *tail = it;
            CALL_CDECL(0x54a2d0, FIELD(uint32_t, stage, 0x54));
        } else {
            CALL_THIS(0x4137c0, &it, *(uint32_t *)head->map, head->map);
            *head = it;
        }
    }

    Node_410b50 *items = (Node_410b50 *)(stage + 0x1c), *own = (Node_410b50 *)(stage + 4);
    items->vt = 0x5da678;
    if (items->next) {
        if (items->next != items) unlink_410b50(items);
        else if (items->obj) CALL_THIS(VIRTUAL(items->obj, 0x1c), items->obj, 1);
        items->prev = 0;
        items->next = 0;
    }
    Node_410b50 *ring = own->next;
    items->obj = 0;
    items->vt = 0x5da448;
    own->vt = 0x5da670;
    if (ring) {
        if (ring == own) CALL_CDECL(0x54a2d0, own->obj);
        else unlink_410b50(own);
    }
}
