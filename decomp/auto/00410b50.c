#include "../pictures.h"

typedef struct { uint8_t alloc, pad[3]; char *ptr; uint32_t len, res; } Str_410b50;
/* a shared pointer: everyone holding the same object is linked in a ring, the last one frees it */
typedef struct Node_410b50 { uint32_t vt, obj; struct Node_410b50 *next, *prev; } Node_410b50;
typedef struct { uint32_t first, last, next, map; } Iter_410b50;

/* builds a string from a C string where a call takes it by value */
#define TEXT(w, s, byte) CALL(String_Construct, w, s, byte)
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
    if (CALL(Registry_CheckConfig, GAME_VAR(uint32_t, 0x5f32f0))) return;
    uint8_t byte12 = ORIG_STACK(uint8_t, 0x12), byte13 = ORIG_STACK(uint8_t, 0x13);
    Str_410b50 dir;
    dir.alloc = byte13;
    CALL(RefString_Release, &dir, 0);
    {
        uint32_t key[4], section[4];
        TEXT(key, STR(0x5eb728, "CommonDir"), &byte13);
        TEXT(section, STR(0x5eb720, "system"), &byte12);
        if (CALL(Registry_QueryString, CALL(sub_4117c0, self), W(section), W(key), &dir, 0x100)) {
            uint32_t key2[4], section2[4];
            TEXT(key2, STR(0x5eb714, "InstallDirJ"), &byte12);
            TEXT(section2, STR(0x5eb720, "system"), &byte13);
            if (CALL(Registry_QueryString, CALL(sub_4117c0, self), W(section2), W(key2), &dir, 0x100)) {
                Str_410b50 found;
                uint32_t got = CALL(sub_5412d0, &found);
                CALL(String_AssignSub, &dir, got, 0, GAME_VAR(uint32_t, String_NoPosition));
                CALL(RefString_Release, &found, 1);
            }
            CALL(Path_StripFileName, &dir);
            CALL(String_AppendN, &dir, STR(0x5eb6f4, "Yu-Gi-Oh! Power of Chaos Common"), __builtin_strlen((char *)STR(0x5eb6f4, "Yu-Gi-Oh! Power of Chaos Common")));
            uint32_t value[4], key3[4], section3[4];
            *(uint8_t *)value = dir.alloc;
            CALL(RefString_Release, value, 0);
            CALL(String_AssignSub, value, &dir, 0, GAME_VAR(uint32_t, String_NoPosition));
            TEXT(key3, STR(0x5eb728, "CommonDir"), &byte12);
            TEXT(section3, STR(0x5eb720, "system"), &byte13);
            CALL(RegSetValue_482540, CALL(sub_4117c0, self), W(section3), W(key3), W(value));
        }
    }
    {
        Str_410b50 path, name;
        CALL(String_ConcatCStr_404300, &path, &dir, STR(0x5eb6e8, "\\system.dat"));
        const char *text = path.ptr ? path.ptr : (char *)String_Empty;
        name.alloc = byte12;
        CALL(RefString_Release, &name, 0);
        CALL(String_AssignN, &name, text, __builtin_strlen(text));
        uint8_t *config = (uint8_t *)GAME_VAR(uint32_t, 0x5f33fc);
        if (CALL(String_CompareCStr, &name, 0x5f23d4)) {
            CALL(String_AssignSub, config + 0x34, &name, 0, GAME_VAR(uint32_t, String_NoPosition));
            if (CALL(sub_483440, config)) config[0x30] = 1;
        }
        CALL(RefString_Release, &name, 1);

        if (FIELD(uint8_t, GAME_VAR(uint32_t, 0x5f33fc), 0x30) || !CALL(Save_IsValid)) {
            WIN32(CreateDirectoryA, dir.ptr ? dir.ptr : (char *)0x5da40c, 0);
            CALL(Save_Reset);
            CALL(Deck_MakeStarter);
            CALL(Deck_RemoveForbidden);
            uint32_t file[4];
            *(uint8_t *)file = byte12;
            CALL(RefString_Release, file, 0);
            CALL(String_AssignN, file, STR(0x5eb6dc, "deck.ydc"), __builtin_strlen((char *)STR(0x5eb6dc, "deck.ydc")));
            CALL(ParseCtx_Run, CALL(sub_4117d0, self), 0, W(file));
        }
        uint32_t file[4];
        *(uint8_t *)file = byte12;
        CALL(RefString_Release, file, 0);
        CALL(String_AssignN, file, STR(0x5eb6dc, "deck.ydc"), __builtin_strlen((char *)STR(0x5eb6dc, "deck.ydc")));
        CALL(sub_44aa00, CALL(sub_4117d0, self), W(file));
        CALL_CDECL(0x5be090);
        CALL(RefString_Release, &path, 1);
    }
    CALL(RefString_Release, &dir, 1);
    CALL(Region_Init);
    int language = GAME_VAR(int, 0x5eb614);
    if (language < 0) language = (uint16_t)CALL(Language_Get);
    CALL(SetLanguage_47b520, language);

    uint32_t cursor[4];
    *(uint8_t *)cursor = byte12;
    CALL(RefString_Release, cursor, 0);
    CALL(String_AssignN, cursor, STR(0x5eb6c0, "Mege/cursor/cursor_?.txt"), __builtin_strlen((char *)STR(0x5eb6c0, "Mege/cursor/cursor_?.txt")));
    if (CALL_THIS(VIRTUAL(self + 0x2e4, 0), self + 0x2e4, W(cursor))) {
        CALL(Window_HideCursor, CALL(ThreadTable_FindCurrent_494680) + 0x14, 0);
        WIN32(MessageBoxA, FIELD(uint32_t, FIELD(uint32_t, self, 4), 0x1c), STR(0x5eb694, "Fatal Error!"), STR(0x5eb6a4, "Yu-Gi-Oh! Yugi Chaos Reborn"), 0);
        return;
    }
    if (!GAME_VAR(uint8_t, 0x5f2fbc) && GAME_VAR(uint16_t, 0xa53cc6) && !CALL_THIS(AT_sub_4109b0, self)) {
        CALL(Window_HideCursor, CALL(ThreadTable_FindCurrent_494680) + 0x14, 0);
        WIN32(MessageBoxA, FIELD(uint32_t, FIELD(uint32_t, self, 4), 0x1c), STR(0x5eb684, "Sound Error!"), STR(0x5eb6a4, "Yu-Gi-Oh! Yugi Chaos Reborn"), 0);
        CALL(Window_HideCursor, CALL(ThreadTable_FindCurrent_494680) + 0x14, 1);
    }
    CALL(sub_5c0390, GAME_VAR(uint16_t, 0xa53cc6) >> 4);
    CALL(Duel_CanViewAll, 0x80000100);
    int full = GAME_VAR(int, 0x5eb610);
    if (full < 0) {
        full = GAME_VAR(uint32_t, 0xa53cc8) & 0xffff;
        GAME_VAR(int, 0x5eb610) = full;
    }
    GAME_VAR(uint16_t, 0xa53cc8) = full;
    CALL(Setup_4a8cd0, self + 0xc, full != 0, 800, 600, full);
    CALL_THIS(AT_Menu_CheckSelectedItem, self + 0x240, GAME_VAR(uint32_t, 0x5eb610));
    FIELD(uint8_t, FIELD(uint32_t, self, 4), 0x85) = 1;
    CALL(Mt_Seed, 0x5f25e8, WIN32(GetTickCount));
    uint32_t *link = (uint32_t *)CALL(Mem_Alloc, 8);
    if (link) {
        link[1] = (uint32_t)self;
        link[0] = 0x5da6a8;
    }

    /* the game keeps pointers to these three, so they stay where the original has them */
    uint8_t *stage = (uint8_t *)guest_frame() + 0x60, *clock = (uint8_t *)guest_frame() + 0x110;
    Node_410b50 *held = (Node_410b50 *)(guest_frame() + 0x1c);
    /* the node passed by value points at itself, where the call puts it */
    uint32_t passed = guest_frame() - 16;
    CALL(sub_55c4a0, stage, STR(0x5da670, " 'A"), link, passed, passed);
    FIELD(uint32_t, stage, 0x18) = 0;
    FIELD(uint32_t, stage, 0x14) = 1;
    CALL(RefNode_Assign, CALL(sub_4117b0, self), STR(0x5da680, "`'A"), stage, 0, 0);
    CALL(sub_558bc0);
    CALL(sub_5456d0, clock);
    CALL(sub_5456e0, clock, GAME_VAR(uint32_t, 0x5eb618));

    held->obj = 0;
    held->vt = 0x5da6a0;
    held->prev = 0;
    held->next = 0;
    if (GAME_VAR(uint8_t, 0x5f2fbe)) {
        uint8_t *shown = (uint8_t *)CALL(Mem_Alloc, 0x60);
        if (shown) {
            CALL(sub_5492a0, shown);
            uint8_t *label = shown + 0x10;
            CALL(sub_544940, label);
            FIELD(void *, shown, 0x5c) = clock;
            FIELD(uint32_t, shown, 0) = 0x5da68c;
            CALL(sub_544b40, label, 0x101010);
            CALL(sub_5451e0, label, 1, 1);
        }
        CALL_THIS(VIRTUAL(held, 4), held);
        if (shown) {
            held->obj = (uint32_t)shown;
            held->next = held;
            held->prev = held;
        }
    }
    if ((uint8_t)CALL(sub_4a8d40, self + 0xc)) WIN32(Sleep, 400);

    while ((uint8_t)CALL(MessagePump_493d50, FIELD(uint32_t, self, 4))) {
        CALL(sub_479af0, self + 0x410);
        CALL_THIS(VIRTUAL(self + 0x248, 0x3c), self + 0x248);
        CALL(MovePointer_47fd20, self + 0x27c, 1);
        uint32_t found, it = *(uint32_t *)CALL(FirstNode_4128d0, 0x5f3328, &found);
        while (it != GAME_VAR(uint32_t, 0x5f332c)) {
            uint8_t *group = (uint8_t *)FIELD(uint32_t, it, 0xc);
            for (uint32_t p = FIELD(uint32_t, group, 8); p != FIELD(uint32_t, group, 0xc);)
                if (!FIELD(uint8_t, FIELD(uint32_t, p, 4), 4)) p = CALL(Erase_412590, group + 4, p);
                else p += 0x10;
            CALL(TreeIter_Next_412a60, &it);
        }
        CALL(TypeKey_47a790, self + 0xe0c);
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
                    uint32_t back = CALL(sub_411750, view, 2);
                    CALL_THIS(VIRTUAL(back, 0xc), back, screen, 0, 0, 0, 0, 0);
                    view[0x45] = 0;
                }
            }
            if (draw) {
                CALL_THIS(VIRTUAL(screen, 0xc), screen, FIELD(uint32_t, view, 0x18), 0, 0, 0, 0, 0);
                CALL(Wipe_Run, FIELD(uint32_t, view, 0x6c), screen, FIELD(uint32_t, view, 0x28), 0, 0, FIELD(uint32_t, view, 0x4c), 0, 0xff, 0);
                CALL(Slide_55c370, view + 0x48);
                if (view[0x60]) view[0x44] = 0;
            }
        }
        CALL(StopIfRunning_5c0340);
        CALL_THIS(VIRTUAL(self + 0xc, 4), self + 0xc, 0, 1);
        CALL(Wait_545780, clock);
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
    CALL_THIS(AT_sub_5be820, clock);

    /* the queue of the stage: destroy what is left in it */
    Iter_410b50 *head = (Iter_410b50 *)(stage + 0x34), *tail = head + 1;
    while (FIELD(uint32_t, stage, 0x5c)) {
        uint32_t item = head->next;
        head->next = item + 0x14;
        CALL(SharedRef_Detach, item);
        if (--FIELD(uint32_t, stage, 0x5c) && head->next != head->last) continue;
        uint32_t *slot = (uint32_t *)head->map;
        head->map += 4;
        CALL(Mem_Free, *slot);
        Iter_410b50 it;
        if (!FIELD(uint32_t, stage, 0x5c)) {
            CALL(Obj_ZeroInit, &it);
            *head = it;
            *tail = it;
            CALL(Mem_Free, FIELD(uint32_t, stage, 0x54));
        } else {
            CALL(Obj_4137c0_Init, &it, *(uint32_t *)head->map, head->map);
            *head = it;
        }
    }

    Node_410b50 *items = (Node_410b50 *)(stage + 0x1c), *own = (Node_410b50 *)(stage + 4);
    items->vt = STR(0x5da678, "@'A");
    if (items->next) {
        if (items->next != items) unlink_410b50(items);
        else if (items->obj) CALL_THIS(VIRTUAL(items->obj, 0x1c), items->obj, 1);
        items->prev = 0;
        items->next = 0;
    }
    Node_410b50 *ring = own->next;
    items->obj = 0;
    items->vt = 0x5da448;
    own->vt = STR(0x5da670, " 'A");
    if (ring) {
        if (ring == own) CALL(Mem_Free, own->obj);
        else unlink_410b50(own);
    }
}
