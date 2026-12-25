/* The game object and its main loop */
#include "../types/direct_input.h"
#include "../types/game.h"
#include "../types/game_file.h"
#include "../types/image_list.h"
#include "../types/net_peer.h"
#include "../types/pace.h"
#include "../pictures.h"
#include "../types/pointer_glide.h"
#include "../types/registry.h"
#include "../types/scene_stack.h"

/* builds the one Game object: screen, input, cursor, keys, saves, and the globals that point at them */
GAME_FN(0x40f670, THISCALL, void *, Game_Construct, (uint8_t *self)) {
    Game *game = (Game *)self;
    uint8_t string_alloc = 0;
    uint32_t temp_string[4];

    CALL(ThreadObject_Construct, self);
    game->vtbl2 = ADDR(MessageHandler_Vtable);
    CALL(Display_Construct, &game->display);

    game->main_window[0] = ADDR(MainWindow_Vtable);
    game->main_window[1] = (uint32_t)self;
    CALL(WindowHandlers_AddForCurrentThread, game->main_window);

    GameMouse *mouse = &game->mouse;
    CALL(MouseState_Construct, mouse);
    mouse->consumed = 0;
    mouse->wheel = 0;
    mouse->last_wheel = 0;
    mouse->next_wheel = 0;
    mouse->still_frames = 0;
    mouse->vtbl = ADDR(GameMouse_Vtable);
    Mouse_Object = mouse;
    CALL(Mouse_SetNoClip, mouse, 1);

    PointerGlide *pointer = (PointerGlide *)game->pointer;
    CALL(SoftCursor_Construct, pointer);
    CALL(Tween_Clear, &pointer->time);
    Layout *pictures = (Layout *)(game->pointer + 0x68);
    CALL(ImageList_Construct, pictures);
    CALL(Vector_ConstructWithAlloc, &pictures->name, &string_alloc);
    pictures->list.vtbl = ADDR(Layout_Vtable);
    CALL(ObjectList_Construct, game->pointer + 0xf4);
    FIELD(uint8_t, pointer, 0x10d) = 1;
    FIELD(uint32_t, pointer, 0) = ADDR(Pointer_Vtable);
    Pointer_Object = (uint32_t)pointer;
    pointer->moving = 0;
    pointer->stop_if_moved = 1;
    FIELD(uint32_t, pointer, 0x108) = 0;
    FIELD(uint8_t, pointer, 0x10c) = 0;
    CALL(SoftCursor_SetActive, pointer, 1);

    CALL(Transition_Construct, &game->stage);
    game->stage.vtbl = (ADDR(Keyboard_Vtable) + 0x4);
    CALL(GameKeys_Construct, game->keys);

    FIELD(uint32_t, game->keyboard, 0x118) = 0;
    FIELD(uint8_t, game->keyboard, 0x120) = 0;
    FIELD(uint8_t, game->keyboard, 0x121) = 0;
    FIELD(uint8_t, game->keyboard, 0x122) = 0;
    FIELD(uint32_t, game->keyboard, 0x124) = 0;
    FIELD(uint32_t, game->keyboard, 0) = ADDR(Keyboard_Vtable);
    Keyboard_Object = (DirectKeyboard *)game->keyboard;
    FIELD(uint8_t, game->keyboard, 0x114) = 0;
    FIELD(uint32_t, game->keyboard, 0xc) = 0;
    FIELD(uint32_t, game->keyboard, 0x11c) = 0;
    CALL(WindowHandlers_AddForCurrentThread, game->keyboard);

    CALL(GameObj_GetSelf, &game->unknown_f34);

    Registry *registry = (Registry *)game->registry;
    String *root = (String *)registry;          /* the registry starts with its root key's name */
    root->alloc = string_alloc;
    CALL(String_Tidy, root, 0);
    CALL(Vector_Construct, &registry->keys);
    Registry_Instance = registry;
    CALL(String_Construct, temp_string, STR(0x5eb64c, "SOFTWARE\\KONAMI\\Yu-Gi-Oh! Power Of Chaos"), &string_alloc);
    CALL(String_AssignValue, root, temp_string[0], temp_string[1], temp_string[2], temp_string[3]);

    game->codec = ADDR(Codec_Vtable);
    Cipher_Object = (uint32_t)&game->codec;
    FIELD(uint8_t, game->run_stamp, 4) = 1;
    game->run_stamp[2] = 0;
    game->run_stamp[0] = ADDR(RunStamp_Vtable);
    RunStamp_Instance = (uint32_t)game->run_stamp;

    DeckStore *deck_store = &game->deck_store;
    CALL(Vector_Construct, &deck_store->entries);
    CALL(Buffer_Construct, &deck_store->buffer);
    CALL(SaveFile_Construct, &deck_store->save);
    CALL(Vector_ConstructWithAlloc, (uint8_t *)&deck_store->name, &string_alloc);
    DeckStore_Instance = deck_store;
    CALL(DeckStore_Reset, deck_store);

    CALL(NetPeer_Construct, game->session_manager);
    game->vtbl = ADDR(Game_Vtable);
    game->vtbl2 = (ADDR(Rand_BaseVtable) + 0x8);
    Game_Instance = game;
    game->unknown_1068 = 1;
    CALL(WindowHandlers_AddForCurrentThread, self ? (uint32_t)&game->vtbl2 : 0);
    return self;
}

GAME_FN(0x40fb70, THISCALL, uint32_t, MainWindow_Destruct, (uint32_t *self))
{
    *self = ADDR(MainWindow_Vtable);
    return CALL(WindowHandlers_RemoveForCurrentThread, self);
}

GAME_FN(0x40fb80, THISCALL, void *, MainWindow_Delete, (void *self, uint32_t flags))
{
    *(uint32_t *)self = ADDR(MainWindow_Vtable);
    CALL(WindowHandlers_RemoveForCurrentThread, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}

/* sets an object's vtable pointer */
GAME_FN(0x410040, THISCALL, void, Codec_Destruct, (void *self)) {
    FIELD(uint32_t, self, 0) = ADDR(Codec_Vtable);
}

/* sets the object's vtable pointer */
GAME_FN(0x410050, THISCALL, void, RunStamp_Destruct, (void *self)) {
    *(uint32_t *)self = ADDR(RunStamp_Vtable);
}

GAME_DELETE(0x410300, Game_Delete, Game_Destruct)

/* tears down the pad, the DirectInput keyboard and the key bindings of one key setup */
GAME_FN(0x4105c0, THISCALL, uint32_t, GameKeys_Destruct, (void *self)) {
    CALL(Pad_Destruct, (uint8_t *)self + 0x7e0);
    CALL(DirectKeyboard_Destruct, (uint8_t *)self + 0x5cc);
    return CALL(KeyBindings_Destruct, self);
}

/* destructor: resets each member's vtable, then tears every member down in reverse order */
GAME_FN(0x410640, THISCALL, uint32_t, Game_Destruct, (Game *self)) {
    uint32_t *second_base;
    DeckStore *store;
    GameFile *save;
    uint8_t *keys, *pointer;
    Stage *stage;
    SharedRef *script;
    uint32_t *object_list;
    uint32_t key;
    Layout *layout;

    self->vtbl = ADDR(Game_Vtable);
    second_base = &self->vtbl2;
    self->vtbl2 = ADDR(Rand_BaseVtable) + 0x8;
    CALL(Audio_Shutdown);
    CALL(WindowHandlers_RemoveForCurrentThread, (uint32_t)(self ? second_base : NULL));
    CALL(NetPeer_Destruct, (NetPeer *)self->session_manager);

    store = &self->deck_store;
    CALL(String_Tidy, &store->name, 1);
    save = (GameFile *)store->save.file;
    save->vtbl = ADDR(SaveFile_Vtable);
    CALL(GameFile_Close, save);
    CALL(String_Tidy, &store->save.path, 1);
    CALL(GameFile_Destruct, save);
    CALL(Buffer_Destruct, &store->buffer);
    CALL(Vector_DestroyAll, &store->entries);

    self->run_stamp[0] = ADDR(RunStamp_Vtable);
    self->codec = ADDR(Codec_Vtable);
    CALL(Registry_Close, self->registry);
    CALL_THIS(AT_Trunk_BeforeAdd, &self->unknown_f34);

    *(uint32_t *)self->keyboard = ADDR(Keyboard_Vtable);
    CALL(WindowHandlers_RemoveForCurrentThread, (uint32_t)self->keyboard);

    keys = self->keys;
    CALL(Pad_Destruct, keys + 0x7e0);
    CALL(DirectKeyboard_Destruct, keys + 0x5cc);
    CALL(KeyBindings_Destruct, keys);

    stage = &self->stage;
    stage->vtbl = ADDR(Transition_Vtable);
    script = &stage->script;
    script->vtbl = ADDR(SceneStackRef_Vtable);
    CALL(SharedRef_ReleaseSceneStack, script);
    script->vtbl = ADDR(BaseRef_Vtable);
    CALL(Slide_Destruct, (uint8_t *)stage + 0x48);
    CALL(Array_DestructEach, (uint32_t)stage->layers, 0x10, 4, AT_SharedRef_DestructLayer);

    pointer = self->pointer;
    *(uint32_t *)pointer = ADDR(Pointer_Vtable);
    object_list = (uint32_t *)(pointer + 0xf4);
    object_list[0] = ADDR(ObjectList_Vtable);
    key = (uint32_t)object_list;
    CALL(DwordMap_EraseKey, ADDR(ObjectList_Set), &key);
    CALL(Vector_DestroyAll, object_list ? (Vector *)(object_list + 1) : NULL);

    layout = (Layout *)(pointer + 0x68);
    CALL(String_Tidy, &layout->name, 1);
    CALL(ImageList_Destruct, &layout->list);
    CALL(SoftCursor_Destruct, pointer);

    self->mouse.vtbl = ADDR(GameMouse_Vtable);
    CALL(MouseState_Destruct, &self->mouse);

    self->main_window[0] = ADDR(MainWindow_Vtable);
    CALL(WindowHandlers_RemoveForCurrentThread, (uint32_t)self->main_window);

    CALL(Display_Destruct, &self->display);
    return CALL(ThreadObject_Destruct, (uint32_t *)self);
}

/* drops and rebuilds the display surfaces for the chosen mode, then updates the display menu */
GAME_FN(0x4108c0, THISCALL, uint32_t, Game_ApplyDisplayMode, (Game *self, uint32_t mode)) {
    Display *display = &self->display;

    CALL(Display_ReleaseSurfaces, display);

    switch (mode) {
    default:
        CALL(Display_CreateSurfaces, display, 0x320, 0x258, 1, 0x10);
        /* fall through */
    case 0x18:
        CALL(Display_CreateSurfaces, display, 0x320, 0x258, 1, 0x18);
        /* fall through */
    case 0x20:
        CALL(Display_CreateSurfaces, display, 0x320, 0x258, 1, 0x20);
        /* fall through */
    case 0:
        CALL(Display_CreateSurfaces, display, 0x320, 0x258, 0, 0);
        break;
    }

    CALL(Display_FinishModeChange, display);
    uint8_t fullscreen = (uint8_t)CALL(Display_IsFullscreen, display);
    uint32_t selection = CALL_THIS(0x4a8d80, display);
    if (fullscreen == 0) {
        selection = 0;
    }
    Config_DisplayMode = selection;
    return CALL_THIS(AT_MainWindow_CheckDisplayMenu, self->main_window, selection);
}

/* String_Free, keeping the user count in a local the way this function does */
static void release(String *s)
{
    if (s->text != NULL) {
        uint8_t *users = (uint8_t *)s->text - 1;
        uint8_t count = *users;
        if (count == 0 || count == 0xff) CALL(Mem_Free, users);
        else *users = count - 1;
    }
    String_Reset(s);
}

/* Looks for dummy.txt under up to 6 audio folders, starting with the language's, and starts the sound there. */
GAME_FN(0x4109b0, CDECLCALL, uint32_t, Audio_InitFiles, (void)) {
    struct {
        String path;
        String built;
        String full;
        GameFile file;
    } frame;

    String *path = &frame.path;
    String *built = &frame.built;
    String *full = &frame.full;
    GameFile *file = &frame.file;

    CALL(GameFile_Construct, file);
    path->alloc = 0;
    CALL(String_Tidy, path, 0);

    int32_t attempt = 0;
    for (;;) {
        int32_t pick = (int32_t)(((uint32_t)CALL(Language_Get) & 0xffff) + (uint32_t)attempt);
        uint32_t folder = CALL(Audio_BuildPath, built, pick % 6);
        CALL(String_AssignSub, path, folder, 0, String_NoPosition);
        release(built);

        uint32_t dummy = CALL(String_ConcatCStr, full, path, STR(0x5eb678, "/dummy.txt"));
        uint8_t found = CALL(GameFile_LoadInSearchPaths, file, dummy) == 0;
        release(full);
        if (found) break;
        if (++attempt >= 6) break;
    }

    uint32_t result = CALL(Audio_Init, String_Text(path)) & 0xff;
    release(path);
    CALL(GameFile_Destruct, file);
    return result;
}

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

GAME_FN(0x4117b0, THISCALL, uint32_t, Game_GetStage, (Game *self)) {
    return (uint32_t)&self->stage;
}

GAME_FN(0x4117c0, THISCALL, uint32_t, Game_GetRegistry, (Game *self)) {
    return (uint32_t)&self->registry;
}

GAME_FN(0x4117d0, THISCALL, uint32_t, Game_GetDeckStore, (Game *self)) {
    return (uint32_t)&self->deck_store;
}

/* returns this unchanged */
GAME_FN(0x5c0070, THISCALL, uint32_t, GameObj_GetSelf, (uint32_t self)) {
    return self;
}
