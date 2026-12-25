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
GAME_FN(0x410b50, THISCALL, void, Game_RunLoop, (uint8_t *self))
{
    if (CALL(Registry_CheckConfig, RunStamp_Instance)) return;
    uint8_t byte12 = ORIG_STACK(uint8_t, 0x12), byte13 = ORIG_STACK(uint8_t, 0x13);
    Str_410b50 dir;
    dir.alloc = byte13;
    CALL(String_Tidy, &dir, 0);
    {
        uint32_t key[4], section[4];
        TEXT(key, STR(0x5eb728, "CommonDir"), &byte13);
        TEXT(section, STR(0x5eb720, "system"), &byte12);
        if (CALL(Registry_QueryString, CALL(Game_GetRegistry, self), W(section), W(key), &dir, 0x100)) {
            uint32_t key2[4], section2[4];
            TEXT(key2, STR(0x5eb714, "InstallDirJ"), &byte12);
            TEXT(section2, STR(0x5eb720, "system"), &byte13);
            if (CALL(Registry_QueryString, CALL(Game_GetRegistry, self), W(section2), W(key2), &dir, 0x100)) {
                Str_410b50 found;
                uint32_t got = CALL(Path_GetCurrentDir, &found);
                CALL(String_AssignSub, &dir, got, 0, String_NoPosition);
                CALL(String_Tidy, &found, 1);
            }
            CALL(Path_StripFileName, &dir);
            CALL(String_AppendN, &dir, STR(0x5eb6f4, "Yu-Gi-Oh! Power of Chaos Common"), __builtin_strlen((char *)STR(0x5eb6f4, "Yu-Gi-Oh! Power of Chaos Common")));
            uint32_t value[4], key3[4], section3[4];
            *(uint8_t *)value = dir.alloc;
            CALL(String_Tidy, value, 0);
            CALL(String_AssignSub, value, &dir, 0, String_NoPosition);
            TEXT(key3, STR(0x5eb728, "CommonDir"), &byte12);
            TEXT(section3, STR(0x5eb720, "system"), &byte13);
            CALL(Registry_SetString, CALL(Game_GetRegistry, self), W(section3), W(key3), W(value));
        }
    }
    {
        Str_410b50 path, name;
        CALL(String_ConcatCStr, &path, &dir, STR(0x5eb6e8, "\\system.dat"));
        const char *text = path.ptr ? path.ptr : (char *)ADDR(String_Empty);
        name.alloc = byte12;
        CALL(String_Tidy, &name, 0);
        CALL(String_AssignN, &name, text, __builtin_strlen(text));
        uint8_t *config = (uint8_t *)(uint32_t)SaveFile_Instance;
        if (CALL(String_CompareCStr, &name, ADDR(String_Blank))) {
            CALL(String_AssignSub, config + 0x34, &name, 0, String_NoPosition);
            if (CALL(SaveFile_Load, config)) config[0x30] = 1;
        }
        CALL(String_Tidy, &name, 1);

        if (FIELD(uint8_t, (uint32_t)SaveFile_Instance, 0x30) || !CALL(Save_IsValid)) {
            WIN32(CreateDirectoryA, dir.ptr ? dir.ptr : (char *)ADDR(String_Empty), 0);
            CALL(Save_Reset);
            CALL(Deck_MakeStarter);
            CALL(Deck_RemoveForbidden);
            uint32_t file[4];
            *(uint8_t *)file = byte12;
            CALL(String_Tidy, file, 0);
            CALL(String_AssignN, file, STR(0x5eb6dc, "deck.ydc"), __builtin_strlen((char *)STR(0x5eb6dc, "deck.ydc")));
            CALL(DeckStore_SaveDeck, CALL(Game_GetDeckStore, self), 0, W(file));
        }
        uint32_t file[4];
        *(uint8_t *)file = byte12;
        CALL(String_Tidy, file, 0);
        CALL(String_AssignN, file, STR(0x5eb6dc, "deck.ydc"), __builtin_strlen((char *)STR(0x5eb6dc, "deck.ydc")));
        CALL(DeckStore_LoadMyDeck, CALL(Game_GetDeckStore, self), W(file));
        CALL_CDECL(0x5be090);
        CALL(String_Tidy, &path, 1);
    }
    CALL(String_Tidy, &dir, 1);
    CALL(Region_Init);
    int language = GAME_VAR(int, ADDR(Config_Language));
    if (language < 0) language = (uint16_t)CALL(Language_Get);
    CALL(Language_Apply, language);

    uint32_t cursor[4];
    *(uint8_t *)cursor = byte12;
    CALL(String_Tidy, cursor, 0);
    CALL(String_AssignN, cursor, STR(0x5eb6c0, "Mege/cursor/cursor_?.txt"), __builtin_strlen((char *)STR(0x5eb6c0, "Mege/cursor/cursor_?.txt")));
    if (CALL_THIS(VIRTUAL(self + 0x2e4, 0), self + 0x2e4, W(cursor))) {
        CALL(Window_HideCursor, CALL(ThreadTable_GetApp) + 0x14, 0);
        WIN32(MessageBoxA, FIELD(uint32_t, FIELD(uint32_t, self, 4), 0x1c), STR(0x5eb694, "Fatal Error!"), STR(0x5eb6a4, "Yu-Gi-Oh! Yugi Chaos Reborn"), 0);
        return;
    }
    if (!GAME_VAR(uint8_t, 0x5f2fbc) && Save_Volume && !CALL_THIS(AT_Audio_InitFiles, self)) {
        CALL(Window_HideCursor, CALL(ThreadTable_GetApp) + 0x14, 0);
        WIN32(MessageBoxA, FIELD(uint32_t, FIELD(uint32_t, self, 4), 0x1c), STR(0x5eb684, "Sound Error!"), STR(0x5eb6a4, "Yu-Gi-Oh! Yugi Chaos Reborn"), 0);
        CALL(Window_HideCursor, CALL(ThreadTable_GetApp) + 0x14, 1);
    }
    CALL(Audio_SetVolumeStep, Save_Volume >> 4);
    CALL(Duel_CanViewAll, 0x80000100);
    int full = GAME_VAR(int, ADDR(Config_DisplayMode));
    if (full < 0) {
        full = GAME_VAR(uint32_t, 0xa53cc8) & 0xffff;
        GAME_VAR(int, ADDR(Config_DisplayMode)) = full;
    }
    GAME_VAR(uint16_t, 0xa53cc8) = full;
    CALL(Display_SetMode, self + 0xc, full != 0, 800, 600, full);
    CALL_THIS(AT_MainWindow_CheckDisplayMenu, self + 0x240, Config_DisplayMode);
    FIELD(uint8_t, FIELD(uint32_t, self, 4), 0x85) = 1;
    CALL(Random_Seed, ADDR(Rand_Twister), WIN32(GetTickCount));
    uint32_t *link = (uint32_t *)CALL(Mem_Alloc, 8);
    if (link) {
        link[1] = (uint32_t)self;
        link[0] = (ADDR(GameScreenRef_Vtable) + 0x8);
    }

    /* the game keeps pointers to these three, so they stay where the original has them */
    uint8_t *stage = (uint8_t *)guest_frame() + 0x60, *clock = (uint8_t *)guest_frame() + 0x110;
    Node_410b50 *held = (Node_410b50 *)(guest_frame() + 0x1c);
    /* the node passed by value points at itself, where the call puts it */
    uint32_t passed = guest_frame() - 16;
    CALL(SceneStack_Construct, stage, ADDR(SceneFactoryRef_Vtable), link, passed, passed);
    FIELD(uint32_t, stage, 0x18) = 0;
    FIELD(uint32_t, stage, 0x14) = 1;
    CALL(Stage_SetScript, CALL(Game_GetStage, self), ADDR(SceneStackRef_Vtable), stage, 0, 0);
    CALL(Wipe_EnsureTables);
    CALL(Pace_Construct, clock);
    CALL(Pace_Init, clock, GAME_VAR(uint32_t, 0x5eb618));

    held->obj = 0;
    held->vt = ADDR(GameScreenRef_Vtable);
    held->prev = 0;
    held->next = 0;
    if (FPS_IsShown) {
        uint8_t *shown = (uint8_t *)CALL(Mem_Alloc, 0x60);
        if (shown) {
            CALL(GdiHook_Construct, shown);
            uint8_t *label = shown + 0x10;
            CALL(Font_Construct, label);
            FIELD(void *, shown, 0x5c) = clock;
            FIELD(uint32_t, shown, 0) = ADDR(FPS_Vtable);
            CALL(Font_SetShadowColor, label, 0x101010);
            CALL(Font_SetOffset, label, 1, 1);
        }
        CALL_THIS(VIRTUAL(held, 4), held);
        if (shown) {
            held->obj = (uint32_t)shown;
            held->next = held;
            held->prev = held;
        }
    }
    if ((uint8_t)CALL(Display_IsFullscreen, self + 0xc)) WIN32(Sleep, 400);

    while ((uint8_t)CALL(WinApp_PumpMessages, FIELD(uint32_t, self, 4))) {
        CALL(GameKeys_Update, self + 0x410);
        CALL_THIS(VIRTUAL(self + 0x248, 0x3c), self + 0x248);
        CALL(PointerGlide_Step, self + 0x27c, 1);
        uint32_t found, it = *(uint32_t *)CALL(DwordMap_Begin, ADDR(ObjectList_Set), &found);
        while (it != ObjectList_SetHead) {
            uint8_t *group = (uint8_t *)FIELD(uint32_t, it, 0xc);
            for (uint32_t p = FIELD(uint32_t, group, 8); p != FIELD(uint32_t, group, 0xc);)
                if (!FIELD(uint8_t, FIELD(uint32_t, p, 4), 4)) p = CALL(Vector_EraseGameScreen, group + 4, p);
                else p += 0x10;
            CALL(DwordMap_Next, &it);
        }
        CALL(Keyboard_TypeKey, self + 0xe0c);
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
                    uint32_t back = CALL(Stage_GetLayer, view, 2);
                    CALL_THIS(VIRTUAL(back, 0xc), back, screen, 0, 0, 0, 0, 0);
                    view[0x45] = 0;
                }
            }
            if (draw) {
                CALL_THIS(VIRTUAL(screen, 0xc), screen, FIELD(uint32_t, view, 0x18), 0, 0, 0, 0, 0);
                CALL(Wipe_Run, FIELD(uint32_t, view, 0x6c), screen, FIELD(uint32_t, view, 0x28), 0, 0, FIELD(uint32_t, view, 0x4c), 0, 0xff, 0);
                CALL(Slide_Update, view + 0x48);
                if (view[0x60]) view[0x44] = 0;
            }
        }
        CALL(Audio_UpdateFades);
        CALL_THIS(VIRTUAL(self + 0xc, 4), self + 0xc, 0, 1);
        CALL(Pace_Wait, clock);
        Game_FrameCount++;
    }

    held->vt = ADDR(GameScreenRef_Vtable);
    if (held->next) {
        if (held->next != held) unlink_410b50(held);
        else if (held->obj) CALL_THIS(VIRTUAL(held->obj, 0xc), held->obj, 1);
        held->prev = 0;
        held->next = 0;
    }
    held->obj = 0;
    held->vt = ADDR(BaseRef_Vtable);
    CALL_THIS(AT_Trunk_BeforeAdd, clock);

    /* the queue of the stage: destroy what is left in it */
    Iter_410b50 *head = (Iter_410b50 *)(stage + 0x34), *tail = head + 1;
    while (FIELD(uint32_t, stage, 0x5c)) {
        uint32_t item = head->next;
        head->next = item + 0x14;
        CALL(SharedRef_DestructScene, item);
        if (--FIELD(uint32_t, stage, 0x5c) && head->next != head->last) continue;
        uint32_t *slot = (uint32_t *)head->map;
        head->map += 4;
        CALL(Mem_Free, *slot);
        Iter_410b50 it;
        if (!FIELD(uint32_t, stage, 0x5c)) {
            CALL(Deque_ConstructIterator, &it);
            *head = it;
            *tail = it;
            CALL(Mem_Free, FIELD(uint32_t, stage, 0x54));
        } else {
            CALL(Deque_InitIterator, &it, *(uint32_t *)head->map, head->map);
            *head = it;
        }
    }

    Node_410b50 *items = (Node_410b50 *)(stage + 0x1c), *own = (Node_410b50 *)(stage + 4);
    items->vt = ADDR(SceneRef_Vtable);
    if (items->next) {
        if (items->next != items) unlink_410b50(items);
        else if (items->obj) CALL_THIS(VIRTUAL(items->obj, 0x1c), items->obj, 1);
        items->prev = 0;
        items->next = 0;
    }
    Node_410b50 *ring = own->next;
    items->obj = 0;
    items->vt = ADDR(BaseRef_Vtable);
    own->vt = ADDR(SceneFactoryRef_Vtable);
    if (ring) {
        if (ring == own) CALL(Mem_Free, own->obj);
        else unlink_410b50(own);
    }
}
