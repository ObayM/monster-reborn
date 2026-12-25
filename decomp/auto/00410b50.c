#include "../types/game.h"
#include "../types/pace.h"
#include "../pictures.h"
#include "../types/scene_stack.h"

/* builds a string from a C string where a call takes it by value */
#define TEXT(w, s, byte) CALL(String_Construct, w, s, byte)
#define W(a) (a)[0], (a)[1], (a)[2], (a)[3]

static void Ring_Leave(SharedRef *n)
{
    n->next->prev = n->prev;
    n->prev->next = n->next;
}

/* the whole game: finds the save folder, plays the sound test, sets up the screen and runs the frame loop
 * until the window closes, then takes everything down */
GAME_FN(0x410b50, THISCALL, void, Game_RunLoop, (Game *self))
{
    if (CALL(Registry_CheckConfig, RunStamp_Instance)) return;
    uint8_t byte12 = ORIG_STACK(uint8_t, 0x12), byte13 = ORIG_STACK(uint8_t, 0x13);
    String dir;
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
                String found;
                uint32_t got = CALL(Path_GetCurrentDir, &found);
                CALL(String_AssignSub, &dir, got, 0, String_NoPosition);
                CALL(String_Tidy, &found, 1);
            }
            CALL(Path_StripFileName, &dir);
            CALL(String_AppendN, &dir, STR(0x5eb6f4, "Yu-Gi-Oh! Power of Chaos Common"),
                __builtin_strlen((char *)STR(0x5eb6f4, "Yu-Gi-Oh! Power of Chaos Common")));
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
        String path, name;
        CALL(String_ConcatCStr, &path, &dir, STR(0x5eb6e8, "\\system.dat"));
        const char *text = String_Text(&path);
        name.alloc = byte12;
        CALL(String_Tidy, &name, 0);
        CALL(String_AssignN, &name, text, __builtin_strlen(text));
        SaveFile *save = SaveFile_Instance;
        if (CALL(String_CompareCStr, &name, ADDR(String_Blank))) {
            CALL(String_AssignSub, &save->path, &name, 0, String_NoPosition);
            if (CALL(SaveFile_Load, save)) save->needs_reset = 1;
        }
        CALL(String_Tidy, &name, 1);

        if (SaveFile_Instance->needs_reset || !CALL(Save_IsValid)) {
            WIN32(CreateDirectoryA, String_Text(&dir), 0);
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
    int language = Config_Language;
    if (language < 0) language = (uint16_t)CALL(Language_Get);
    CALL(Language_Apply, language);

    uint32_t cursor[4];
    *(uint8_t *)cursor = byte12;
    CALL(String_Tidy, cursor, 0);
    CALL(String_AssignN, cursor, STR(0x5eb6c0, "Mege/cursor/cursor_?.txt"),
        __builtin_strlen((char *)STR(0x5eb6c0, "Mege/cursor/cursor_?.txt")));
    if (CALL_THIS(VIRTUAL((uint8_t *)self + 0x2e4, 0), (uint8_t *)self + 0x2e4, W(cursor))) {
        CALL(Window_HideCursor, CALL(ThreadTable_GetApp) + 0x14, 0);
        WIN32(MessageBoxA, FIELD(uint32_t, self->unknown_04, 0x1c), STR(0x5eb694, "Fatal Error!"),
            STR(0x5eb6a4, "Yu-Gi-Oh! Yugi Chaos Reborn"), 0);
        return;
    }
    if (!Audio_Disabled && Save_Volume && !CALL_THIS(AT_Audio_InitFiles, self)) {
        CALL(Window_HideCursor, CALL(ThreadTable_GetApp) + 0x14, 0);
        WIN32(MessageBoxA, FIELD(uint32_t, self->unknown_04, 0x1c), STR(0x5eb684, "Sound Error!"),
            STR(0x5eb6a4, "Yu-Gi-Oh! Yugi Chaos Reborn"), 0);
        CALL(Window_HideCursor, CALL(ThreadTable_GetApp) + 0x14, 1);
    }
    CALL(Audio_SetVolumeStep, Save_Volume >> 4);
    CALL(Duel_CanViewAll, 0x80000100);
    int mode = Config_DisplayMode;
    if (mode < 0) {
        mode = GAME_VAR(uint32_t, ADDR(Save_DisplayMode)) & 0xffff;
        Config_DisplayMode = mode;
    }
    Save_DisplayMode = mode;
    CALL(Display_SetMode, &self->display, mode != 0, 800, 600, mode);
    CALL_THIS(AT_MainWindow_CheckDisplayMenu, self->main_window, Config_DisplayMode);
    FIELD(uint8_t, self->unknown_04, 0x85) = 1;
    CALL(Random_Seed, ADDR(Rand_Twister), WIN32(GetTickCount));
    uint32_t *link = (uint32_t *)CALL(Mem_Alloc, 8);
    if (link) {
        link[1] = (uint32_t)self;
        link[0] = (ADDR(GameScreenRef_Vtable) + 0x8);
    }

    /* the game keeps pointers to these three, so they stay where the original has them */
    SceneStack *scenes = (SceneStack *)(guest_frame() + 0x60);
    Pace *clock = (Pace *)(guest_frame() + 0x110);
    SharedRef *held = (SharedRef *)(guest_frame() + 0x1c);
    /* the node passed by value points at itself, where the call puts it */
    uint32_t passed = guest_frame() - 16;
    CALL(SceneStack_Construct, scenes, ADDR(SceneFactoryRef_Vtable), link, passed, passed);
    scenes->argument = 0;
    scenes->command = SCENES_GO_TO;
    CALL(Stage_SetScript, CALL(Game_GetStage, self), ADDR(SceneStackRef_Vtable), scenes, 0, 0);
    CALL(Wipe_EnsureTables);
    CALL(Pace_Construct, clock);
    CALL(Pace_Init, clock, Game_FrameTime);

    held->obj = 0;
    held->vtbl = ADDR(GameScreenRef_Vtable);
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
            held->obj = shown;
            held->next = held;
            held->prev = held;
        }
    }
    if ((uint8_t)CALL(Display_IsFullscreen, &self->display)) WIN32(Sleep, 400);

    while ((uint8_t)CALL(WinApp_PumpMessages, self->unknown_04)) {
        CALL(GameKeys_Update, self->keys);
        CALL_THIS(VIRTUAL(&self->mouse, 0x3c), &self->mouse);
        CALL(PointerGlide_Step, self->pointer, 1);
        uint32_t found, it = *(uint32_t *)CALL(DwordMap_Begin, ADDR(ObjectList_Set), &found);
        while (it != ObjectList_SetHead) {
            uint8_t *group = (uint8_t *)FIELD(uint32_t, it, 0xc);
            for (uint32_t p = FIELD(uint32_t, group, 8); p != FIELD(uint32_t, group, 0xc);)
                if (!FIELD(uint8_t, FIELD(uint32_t, p, 4), 4)) p = CALL(Vector_EraseGameScreen, group + 4, p);
                else p += 0x10;
            CALL(DwordMap_Next, &it);
        }
        CALL(Keyboard_TypeKey, self->keyboard);
        Stage *view = &self->stage;
        Surface *screen = &self->display.back;
        uint32_t scene = (uint32_t)self->stage.script.obj;
        if ((uint8_t)CALL_THIS(VIRTUAL(scene, 0x28), scene)) {
            scene = (uint32_t)view->script.obj;
            if (CALL_THIS(VIRTUAL(scene, 0x18), scene, screen)) break;
        } else {
            int draw = 1;
            if (!view->unknown_44 || view->unknown_80[0]) {
                scene = (uint32_t)view->script.obj;
                if (CALL_THIS(VIRTUAL(scene, 0x18), scene, screen)) break;
                if (!view->unknown_44 || view->unknown_80[0]) draw = 0;
                else if (view->unknown_45) {
                    uint32_t back = CALL(Stage_GetLayer, view, 2);
                    CALL_THIS(VIRTUAL(back, 0xc), back, screen, 0, 0, 0, 0, 0);
                    view->unknown_45 = 0;
                }
            }
            if (draw) {
                CALL_THIS(VIRTUAL(screen, SURFACE_DRAW), screen, view->layers[1].obj, 0, 0, 0, 0, 0);
                CALL(Wipe_Run, FIELD(uint32_t, view, 0x6c), screen, view->layers[2].obj, 0, 0,
                    FIELD(uint32_t, view, 0x4c), 0, 0xff, 0);
                CALL(Slide_Update, (uint8_t *)view + 0x48);
                if (FIELD(uint8_t, view, 0x60)) view->unknown_44 = 0;
            }
        }
        CALL(Audio_UpdateFades);
        CALL_THIS(VIRTUAL(&self->display, DISPLAY_UPDATE), &self->display, 0, 1);
        CALL(Pace_Wait, clock);
        Game_FrameCount++;
    }

    held->vtbl = ADDR(GameScreenRef_Vtable);
    if (held->next) {
        if (held->next != held) Ring_Leave(held);
        else if (held->obj) CALL_THIS(VIRTUAL(held->obj, 0xc), held->obj, 1);
        held->prev = 0;
        held->next = 0;
    }
    held->obj = 0;
    held->vtbl = ADDR(BaseRef_Vtable);
    CALL_THIS(AT_Trunk_BeforeAdd, clock);

    /* the screens to go back to: destroy what is left of them */
    SceneDeque *history = &scenes->history;
    DequeCursor *first = &history->first, *last = &history->last;
    while (history->count) {
        uint32_t item = (uint32_t)first->at;
        first->at = (SceneEntry *)(item + 0x14);
        CALL(SharedRef_DestructScene, item);
        if (--history->count && first->at != first->block_end) continue;
        uint32_t *slot = (uint32_t *)first->map;
        first->map++;
        CALL(Mem_Free, *slot);
        DequeCursor cursor_at;
        if (!history->count) {
            CALL(Deque_ConstructIterator, &cursor_at);
            *first = cursor_at;
            *last = cursor_at;
            CALL(Mem_Free, history->map);
        } else {
            CALL(Deque_InitIterator, &cursor_at, *first->map, first->map);
            *first = cursor_at;
        }
    }

    SharedRef *current = &scenes->current.scene, *factory = &scenes->factory;
    current->vtbl = ADDR(SceneRef_Vtable);
    if (current->next) {
        if (current->next != current) Ring_Leave(current);
        else if (current->obj) VCALL(current->obj, 0x1c, 1);
        current->prev = NULL;
        current->next = NULL;
    }
    SharedRef *ring = factory->next;
    current->obj = NULL;
    current->vtbl = ADDR(BaseRef_Vtable);
    factory->vtbl = ADDR(SceneFactoryRef_Vtable);
    if (ring) {
        if (ring == factory) CALL(Mem_Free, factory->obj);
        else Ring_Leave(factory);
    }
}
