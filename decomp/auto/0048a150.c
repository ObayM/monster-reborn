#include "../types/game.h"
#include "../types/keys.h"
#include "../types/list_screen.h"
#include "../pictures.h"
#include "../types/scene_stack.h"
#include "../types/screen.h"

/* slots of the volume scroll bar */
enum { SLIDER_GET_VALUE = 0x2c, SLIDER_UPDATE = 0x34 };

/* a std::string passed by value through the game's own functions, as four words */
typedef union { String s; uint32_t words[4]; } StrArg;
#define PASS_STRING(s) (s).words[0], (s).words[1], (s).words[2], (s).words[3]

static uint32_t text_length(const char *text)
{
    uint32_t n = 0;
    while (text[n]) n++;
    return n;
}

static void tidy(String *s, uint32_t release) {
    CALL(String_Tidy, s, release);
}

static void set_text(String *s, uint8_t alloc, const char *text)
{
    s->alloc = alloc;
    tidy(s, 0);
    CALL(String_AssignN, s, text, text_length(text));
}

static Game *game_of(TitleScreen *self) { return (Game *)self->screen.game; }

static void goto_screen(TitleScreen *self, uint32_t screen)
{
    uint32_t scenes = self->screen.scenes;
    VCALL(scenes, SCENESTACK_GO_TO, screen);
}

static void enter_state(TitleScreen *self, uint32_t state, uint32_t after)
{
    self->state = state;
    self->next_state = after;
    self->time = 0;
}

static void play_sound(uint32_t id)
{
    CALL(Sound_Play, id, 0);
}

static int key_pressed(TitleScreen *self, uint32_t action)
{
    return (uint8_t)CALL(Keys_IsPressed, (GameKeys *)game_of(self)->keys, action);
}

static int mouse_pressed(TitleScreen *self, uint32_t slot)
{
    Game *game = game_of(self);
    GameMouse *mouse = &game->mouse;
    return (uint8_t)VCALL(mouse, slot);
}

static void keep_screen(TitleScreen *self, uint32_t dst)
{
    Game *game = game_of(self);
    uint32_t copy = CALL(Stage_GetLayer, &game->stage, 1);
    DRAW_PART(copy, dst, 0, 0, 0, 0);
}

static void start_fade(TitleScreen *self, uint32_t speed)
{
    Game *game = game_of(self);
    CALL(Transition_Start, &game->stage, speed, 0x10, 0, 0x100);
}

static uint32_t idle_frames(void)
{
    uint32_t keys = Keys_Object->idle_frames;
    uint32_t mouse = Mouse_Object->still_frames;
    return keys < mouse ? keys : mouse;
}

static int set_up_duel(uint32_t which)
{
    String name;
    String *made = (String *)CALL(Deck_GetCpuFileName, &name);
    int found = CALL(Duel_SetUp, which, String_Text(made));
    tidy(&name, 1);
    return found;
}

/* lets go of what a SharedRef holds and takes the new object, alone on its ring */
static void set_owned(SharedRef *link, void *obj)
{
    VCALL(link, 4);
    if (obj) {
        link->obj = obj;
        link->prev = link;
        link->next = link;
    }
}

static void drop_owned(SharedRef *link)
{
    VCALL(link, 4);
}

/* the file window's constructor, written out at both places that open one; without widths that vector is
 * set up empty in place */
static ListScreen *make_window(ListScreen *window, Vector *widths, uint8_t widths_alloc, Vector *folder, Vector *more)
{
    uint32_t mouse = (uint32_t)Mouse_Object;
    CALL(Panel_Construct, &window->panel);
    CALL(ScrollBar_ConstructBase, window->scroll);
    CALL(Layout_Construct, window->scroll + 0x64);
    FIELD(uint32_t, window->scroll, 0) = ADDR(InputRef_Vtable) + 8;
    CALL(Surface_Construct, &window->sheet);
    window->state = 0;
    window->chosen_row = -1;
    if (widths) {
        CALL(Vector_ConstructWithAlloc, &window->widths, widths);
    } else {
        window->widths.first = 0;
        window->widths.alloc = widths_alloc;
        window->widths.last = 0;
        window->widths.end = 0;
    }
    CALL(Vector_ConstructWithAlloc, &window->folder, folder);
    CALL(Vector_ConstructWithAlloc, &window->unknown_298, more);
    CALL(TextInput_Construct, &window->name);
    CALL(Vector_Construct, &window->names);
    CALL(SharedRef_ConstructTextStyle, &window->style, 0, 0);
    CALL(SharedRef_ConstructTextStyle, &window->unknown_de4, 0, 0);
    CALL(Button_Construct, &window->ok);
    CALL(Button_Construct, &window->cancel);
    CALL(TextStyle_ConstructHolder, &window->list_text);
    CALL(TextStyle_ConstructHolder, &window->unknown_f98);
    CALL(SharedRef_ConstructQuestionWindow, &window->question, 0, 0);
    CALL(SharedRef_ConstructNoticeWindow, &window->notice, 0, 0);
    CALL(SharedRef_ConstructPanel, &window->warning, 0, 0);
    window->focus = 0;
    window->panel.base.vtbl = ADDR(ListScreen_Vtable);
    window->panel.mouse = mouse;
    window->held_frames = 0;
    window->unknown_fe4 = 1;
    return window;
}

/* a message box showing the game's text number id */
static uint32_t make_message(uint32_t id, uint8_t alloc)
{
    uint8_t *mem = (uint8_t *)CALL(Mem_Alloc, 0x348);
    if (!mem) return 0;
    StrArg text;
    uint32_t words = CALL(Dialog_Text, id);
    CALL(String_Construct, &text.s, words, &alloc);
    uint32_t mouse = CALL(Mouse_Get);
    return CALL(WarningWindow_Construct, mem, mouse, PASS_STRING(text), 0x190, 0x12c);
}

static void update_and_draw_dialogs(uint32_t dst)
{
    CALL(ScreenObject_UpdateAll, 1);
    CALL(ScreenObject_DrawAll, dst, 1);
}

/* runs the title screen for one frame: intro, the menu and its slide-ins, the options, and the dialogs it opens */
GAME_FN(0x48a150, THISCALL, void, TitleScreen_Update, (TitleScreen *self, uint32_t dst))
{
    int timer = self->time += 4;
    switch (self->state) {
    case 0:
        if (timer == 8) play_sound(0x20000001);
        if (self->time < 0x80) {
            int step = self->time / 4;
            Game *game = game_of(self);
            uint32_t odd = step % 2 == 1;
            uint32_t pic = CALL(ImageList_Get, &self->pictures, 3);
            CALL(Transition_DrawProgress, dst, &game->stage, pic, step / 2 * 16, odd);
        } else {
            uint32_t pic = CALL(ImageList_Get, &self->pictures, 3);
            DRAW_PART(dst, pic, 0, 0, 0, 0);
            if (key_pressed(self, KEY_CONFIRM) || mouse_pressed(self, MOUSE_IS_PRESSED2)) {
                keep_screen(self, dst);
                start_fade(self, 0x20);
                BustUpScreen_Kind = 0;
                BustUpScreen_NextScene = SCREEN_JANKEN;
                set_up_duel(0);
                goto_screen(self, SCREEN_BUST_UP);
            } else if (key_pressed(self, 0)) {
                uint8_t *part = (uint8_t *)game_of(self)->unknown_04 + 4;
                VCALL(part, 0x18);
            } else if (idle_frames() > 0x1c2 && self->time >= 0x788) {
                if (!set_up_duel(7)) {
                    keep_screen(self, dst);
                    start_fade(self, 0x20);
                    goto_screen(self, SCREEN_DUEL);
                }
            }
        }
        break;

    case 1:
        if (timer == 8) play_sound(0x20000001);
        if (self->time < 0x100) {
            CALL(TitleScreen_DrawMenuSlide, self, dst, self->time);
        } else {
            CALL(TitleScreen_DrawMenuSlide, self, dst, 0x100);
            int at = FIELD(int32_t, self->pictures.list.names, 7 * 8 + 4);
            int slide = self->time * 4 - 0x400;
            uint32_t pic = CALL(ImageList_Get, &self->pictures, 7);
            VCALL(dst, 0x18, pic, at / 1000, at % 1000, slide, 0, 0, 0);
            if (self->time == 0x13c) {
                VCALL(&self->pictures, 0xc, 5);
                Game_FrameCount = 0;
                enter_state(self, 2, 0);
                CALL(TitleScreen_MoveCursorToItem, self, 2, 0);
            }
        }
        break;

    case 2:
        CALL(TitleScreen_HitTestSubMenu, self);
        CALL(TitleScreen_HandleArrowKeys, self);
        CALL(TitleScreen_DrawMenuSlide, self, dst, 0x100);
        CALL(TitleScreen_DrawSubMenu, self, dst, self->choice, 0x100);
        if (idle_frames() > 0x1c2 && self->time >= 0x708) {
            self->time -= 0x4b0;
            if (!set_up_duel(7)) {
                keep_screen(self, dst);
                start_fade(self, 0x20);
                goto_screen(self, SCREEN_DUEL);
            }
        }
        if (self->choice >= 0 && (key_pressed(self, KEY_CONFIRM) || mouse_pressed(self, MOUSE_IS_PRESSED2))) {
            play_sound(0x10000001);
            enter_state(self, 9, 0);
        } else if (key_pressed(self, 0)) {
            self->choice = 4;
            play_sound(0x10000001);
            enter_state(self, 9, 0);
        }
        break;

    case 3:
        CALL(TitleScreen_HitTestSubMenu, self);
        CALL(TitleScreen_HandleArrowKeys, self);
        CALL(TitleScreen_DrawMenuSlide, self, dst, 0x100);
        CALL(TitleScreen_DrawSubMenu, self, dst, self->choice, 0x100);
        if (key_pressed(self, KEY_CANCEL) || mouse_pressed(self, MOUSE_IS_PRESSED1)) {
            play_sound(0x10000002);
            enter_state(self, 5, 2);
        }
        if (self->choice != 7 && self->choice >= 0
            && (key_pressed(self, KEY_CONFIRM) || mouse_pressed(self, MOUSE_IS_PRESSED2))) {
            play_sound(0x10000001);
            enter_state(self, 9, 0);
            uint32_t high = Level_Stage;
            if (Level_Current + high * 2 != Level_Previous + high * 2) {
                uint32_t file[5];
                StrArg name;
                CALL(Mutex_Construct, file);
                set_text(&name.s, ORIG_STACK(uint8_t, 0x13), (const char *)STR(0x5ebac4, "Yu-Gi-Oh! Power of Chaos!!"));
                CALL(Mutex_CreateAndWait, file, PASS_STRING(name));
                CALL(Save_Reload);
                Level_Previous = Level_Current;
                CALL_CDECL(0x5be090);
                CALL_THIS(0x54d660, file);
                CALL(Mutex_Destruct, file);
            }
        }
        break;

    case 4:
        CALL(TitleScreen_HitTestSubMenu, self);
        CALL(TitleScreen_HandleArrowKeys, self);
        CALL(TitleScreen_DrawMenuSlide, self, dst, 0x100);
        CALL(TitleScreen_DrawSubMenu, self, dst, self->choice, 0x100);
        if (key_pressed(self, KEY_CANCEL) || mouse_pressed(self, MOUSE_IS_PRESSED1)) {
            play_sound(0x10000002);
            enter_state(self, 6, 3);
        }
        if (self->choice >= 0 && (key_pressed(self, KEY_CONFIRM) || mouse_pressed(self, MOUSE_IS_PRESSED2))) {
            play_sound(0x10000001);
            enter_state(self, 9, 0);
        }
        break;

    case 5:
    case 6: {
        CALL(TitleScreen_DrawMenuSlide, self, dst, 0x100);
        uint32_t after = self->next_state;
        int in = (after == 3 ? self->time : 0x20 - self->time) * 8;
        int which = self->state == 6 || after == 4 ? -3 : -1;
        CALL(TitleScreen_DrawSubMenu, self, dst, which, 0x100 - in);
        CALL(TitleScreen_DrawSubMenu, self, dst, -2, in);
        if (self->time == 0x20) {
            uint32_t to = self->next_state;
            enter_state(self, to, 0);
            CALL(TitleScreen_MoveCursorToItem, self, to, 0);
        }
        break;
    }

    case 7: {
        CALL(TitleScreen_DrawMenuSlide, self, dst, 0x100);
        int in = (self->next_state == 8 ? self->time : 0x20 - self->time) * 8;
        CALL(TitleScreen_DrawSubMenu, self, dst, -1, 0x100 - in);
        CALL(TitleScreen_DrawOptions, self, dst, -1, in);
        if (self->time == 0x20) {
            uint32_t to = self->next_state;
            enter_state(self, to, 0);
            CALL(TitleScreen_MoveCursorToItem, self, to, to == 8 ? 9 : 3);
        }
        break;
    }

    case 8: {
        VolumeSlider *slider = &self->volume;
        uint8_t moved = 0;
        if (timer == 4) {
            CALL(Save_Reload);
            slider->value = Save_Volume >> 4;
        }
        uint32_t before = VCALL(slider, SLIDER_GET_VALUE);
        VCALL(slider, SLIDER_UPDATE);
        self->choice = CALL(TitleScreen_HitTestOptions, self);
        CALL(TitleScreen_HandleArrowKeys, self);
        CALL(TitleScreen_DrawMenuSlide, self, dst, 0x100);
        CALL(TitleScreen_DrawOptions, self, dst, self->choice, 0x100);
        VCALL(slider, CONTROL_DRAW, dst);
        if (key_pressed(self, KEY_CANCEL) || mouse_pressed(self, MOUSE_IS_PRESSED1)) {
            play_sound(0x10000002);
            moved = 1;
        }
        if (key_pressed(self, KEY_CONFIRM) || mouse_pressed(self, MOUSE_IS_PRESSED2)) {
            if (self->choice >= 0) play_sound(0x10000001);
            int choice = self->choice;
            switch (choice) {
            case 0:
                if (slider->shown) slider->value -= slider->value > slider->minimum;
                break;
            case 1:
                if (slider->shown) slider->value += slider->value < slider->maximum;
                break;
            case 2: CALL(Game_ApplyDisplayMode, game_of(self), 0); break;
            case 3:
            case 4: CALL(Game_ApplyDisplayMode, game_of(self), 0x10); break;
            case 5: CALL(Game_ApplyDisplayMode, game_of(self), 0x18); break;
            case 6: CALL(Game_ApplyDisplayMode, game_of(self), 0x20); break;
            case 7:
            case 8: Level_Stage = choice == 7; break;
            case 9: Save_UseForbiddenList = !Save_UseForbiddenList; break;
            }
        }
        if (VCALL(slider, SLIDER_GET_VALUE) != before) {
            if (!Save_Volume) {
                Save_Volume = 1;
                CALL_THIS(AT_Audio_InitFiles, game_of(self));
                CALL(Audio_SetVolumeStep, 0);
                CALL(Duel_CanViewAll, 0x80000100);
                play_sound(0x20000001);
            }
            uint32_t volume = VCALL(slider, SLIDER_GET_VALUE);
            CALL(Audio_SetVolumeStep, volume);
        }
        if (moved) {
            uint32_t file[5];
            StrArg name;
            Save_Volume = VCALL(slider, SLIDER_GET_VALUE) << 4;
            Save_DisplayMode = *(uint16_t *)&Config_DisplayMode;
            CALL(Mutex_Construct, file);
            set_text(&name.s, moved, (const char *)STR(0x5ebac4, "Yu-Gi-Oh! Power of Chaos!!"));
            CALL(Mutex_CreateAndWait, file, PASS_STRING(name));
            CALL_CDECL(0x5be090);
            CALL_THIS(0x54d660, file);
            if (!Save_Volume) CALL(Audio_Shutdown);
            set_text(&name.s, moved, (const char *)STR(0x5eb6dc, "deck.ydc"));
            uint32_t config = CALL(DeckFile_GetCurrent);
            if (CALL(DeckStore_LoadMyDeck, config, PASS_STRING(name))) {
                keep_screen(self, dst);
                start_fade(self, 0x1e);
                DeckEdit_NextScene = SCREEN_TITLE;
                goto_screen(self, SCREEN_DECK_EDIT);
            } else {
                enter_state(self, 7, 2);
            }
            CALL(Mutex_Destruct, file);
        }
        break;
    }

    case 9: {
        CALL(TitleScreen_DrawMenuSlide, self, dst, 0x100);
        CALL(TitleScreen_DrawSubMenu, self, dst, self->choice, 0x100);
        if (self->time < 0x40) break;
        uint32_t choice = self->choice;
        switch (choice) {
        case 0:
            enter_state(self, 5, 3);
            break;
        case 1:
            keep_screen(self, dst);
            start_fade(self, 0x1e);
            DeckEdit_NextScene = SCREEN_TITLE;
            goto_screen(self, SCREEN_DECK_EDIT);
            break;
        case 2:
            keep_screen(self, dst);
            start_fade(self, 0x20);
            goto_screen(self, SCREEN_TRUNK);
            break;
        case 3:
            enter_state(self, 7, 8);
            break;
        case 4: {
            uint8_t *part = (uint8_t *)game_of(self)->unknown_04 + 4;
            VCALL(part, 0x18);
            break;
        }
        case 5:
        case 6: {
            uint32_t mode = choice != 5 || CALL(Duel_CanViewAll);
            keep_screen(self, dst);
            start_fade(self, 0x20);
            if (set_up_duel(mode)) {
                DeckEdit_NextScene = SCREEN_TITLE;
                goto_screen(self, SCREEN_DECK_EDIT);
            } else {
                BustUpScreen_Kind = 0;
                BustUpScreen_NextScene = SCREEN_JANKEN;
                goto_screen(self, SCREEN_BUST_UP);
            }
            break;
        }
        case 8: {
            uint8_t widths = ORIG_STACK(uint8_t, 0x13);
            uint8_t folder = ORIG_STACK(uint8_t, 0x1b);
            uint8_t more = ORIG_STACK(uint8_t, 0x1a);
            uint8_t title_alloc = ORIG_STACK(uint8_t, 0x2c);
            uint8_t *window = (uint8_t *)CALL(Mem_Alloc, 0xfec);
            if (window) window = (uint8_t *)make_window((ListScreen *)window, (Vector *)&widths, 0, (Vector *)&folder, (Vector *)&more);
            set_owned((SharedRef *)((uint8_t *)self + 0x1a4), window);
            FIELD(uint32_t, FIELD(uint8_t *, self, 0x1a8), 0xc) = 0xbba;
            String pattern;
            StrArg title;
            StrArg body;
            pattern.alloc = more;
            tidy(&pattern, 0);
            const char *wildcard = (const char *)STR(0x5ebb04, "*.ydr");
            uint32_t length = text_length(wildcard);
            if ((uint8_t)CALL(String_Reserve, &pattern, length, 1)) {
                for (uint32_t i = 0; length > i; i++) pattern.text[i] = wildcard[i];
                CALL(String_SetLength, &pattern, length);
            }
            CALL(String_Construct, &title.s, ADDR(Shared_CurrentDirName), &title_alloc);
            CALL(String_CopyConstruct, &body.s, &pattern);
            uint32_t target = CALL(SharedRef_GetObject, &self->file_window);
            CALL(ListScreen_Open, target, LIST_SCREEN_REPLAY_LOAD, PASS_STRING(body), PASS_STRING(title), 0x190, 0x12c);
            ListScreen *opened = (ListScreen *)self->file_window.obj;
            opened->panel.progress = 0;
            opened->panel.state = PANEL_OPENING;
            tidy(&pattern, 1);
            self->choice = 0x6c;
            break;
        }
        case 9:
            enter_state(self, 6, 4);
            break;
        case 10: {
            Game *game = game_of(self);
            uint8_t *held = (uint8_t *)game + 0x3a0;
            if (!FIELD(uint32_t, held, 4)) {
                uint32_t made = CALL(Surface_MakeNew);
                CALL(SharedRef_Set, held, made);
                uint32_t surface = FIELD(uint32_t, held, 4);
                VCALL(surface, SURFACE_CREATE_CLEARED, 800, 600, 0);
                FIELD(Surface *, held, 4)->keep_pixels = 1;
            }
            DRAW_PART(FIELD(uint32_t, held, 4), dst, 0, 0, 0, 0);
            start_fade(self, 0x20);
            StrArg name;
            name.s.alloc = ORIG_STACK(uint8_t, 0x19);
            name.s.text = 0;
            name.s.length = name.s.room = 0;
            CALL(String_AssignN, &name.s, STR(0x5eb6dc, "deck.ydc"),
                 text_length((const char *)STR(0x5eb6dc, "deck.ydc")));
            uint32_t config = CALL(DeckFile_GetCurrent);
            if (CALL(DeckStore_LoadMyDeck, config, PASS_STRING(name))) {
                DeckEdit_NextScene = SCREEN_LAN;
                goto_screen(self, SCREEN_DECK_EDIT);
            } else {
                goto_screen(self, SCREEN_LAN);
            }
            break;
        }
        case 11: {
            uint8_t widths = ORIG_STACK(uint8_t, 0x19);
            uint8_t folder = ORIG_STACK(uint8_t, 0x1a);
            uint8_t more = ORIG_STACK(uint8_t, 0x1b);
            uint8_t title_alloc = ORIG_STACK(uint8_t, 0x2e);
            uint8_t body_alloc = ORIG_STACK(uint8_t, 0x2f);
            ListScreen *window = (ListScreen *)CALL(Mem_Alloc, sizeof(ListScreen));
            if (window) window = make_window(window, 0, widths, (Vector *)&folder, (Vector *)&more);
            set_owned(&self->file_window, window);
            FIELD(ListScreen *, &self->file_window, 4)->panel.base.layer = 0xbba;
            StrArg title;
            StrArg body;
            CALL(String_Construct, &title.s, ADDR(Shared_CurrentDirName), &title_alloc);
            CALL(String_Construct, &body.s, ADDR(WindowStack_StarText), &body_alloc);
            uint32_t target = CALL(SharedRef_GetObject, &self->file_window);
            CALL(ListScreen_Open, target, LIST_SCREEN_REPLAY_LOAD_ALL, PASS_STRING(body), PASS_STRING(title), 0x190,
                 0x12c);
            ListScreen *opened = (ListScreen *)self->file_window.obj;
            opened->panel.progress = 0;
            opened->panel.state = PANEL_OPENING;
            self->choice = 0x6f;
            break;
        }
        case 0x6c: {
            update_and_draw_dialogs(dst);
            ListScreen *window = (ListScreen *)self->file_window.obj;
            if (window->panel.state != PANEL_CLOSED) break;
            if (window->unknown_fe4) {
                enter_state(self, 3, 0);
                drop_owned(&self->file_window);
                break;
            }
            String typed;
            String path;
            uint32_t got = CALL(ListScreen_GetFilePath, window, &typed);
            CALL(String_ConcatCStr, &path, got, STR(0x5ebaf8, ".ydr"));
            tidy(&typed, 1);
            int found = CALL(Duel_SetUp, 4, path.text ? path.text : (char *)ADDR(String_Empty));
            if (!found) {
                keep_screen(self, dst);
                start_fade(self, 0x13);
                goto_screen(self, SCREEN_DUEL);
            } else {
                uint32_t note = found == 10 ? make_message(0x102e, ORIG_STACK(uint8_t, 0x2b))
                                            : make_message(0x102d, ORIG_STACK(uint8_t, 0x19));
                set_owned(&self->message_box, (void *)note);
                self->choice = 0xd0;
            }
            tidy(&path, 1);
            drop_owned(&self->file_window);
            break;
        }
        case 0x6f: {
            update_and_draw_dialogs(dst);
            ListScreen *window = (ListScreen *)self->file_window.obj;
            if (window->panel.state != PANEL_CLOSED) break;
            if (window->unknown_fe4) {
                enter_state(self, 4, 0);
                drop_owned(&self->file_window);
                break;
            }
            String typed;
            CALL(ListScreen_GetFilePath, window, &typed);
            if (!CALL(DeckStore_OpenTrunkIn, typed.text ? typed.text : (char *)ADDR(String_Empty))) {
                Save_UseForbiddenList = 0;
                uint32_t surface = whole_screen((uint8_t *)game_of(self) + 0x3a0);
                DRAW_PART(surface, dst, 0, 0, 0, 0);
                start_fade(self, 0x20);
                DeckEdit_NextScene = SCREEN_LAN;
                goto_screen(self, SCREEN_DECK_EDIT);
            } else {
                uint32_t note = make_message(0x1029, ORIG_STACK(uint8_t, 0x2d));
                set_owned(&self->message_box, (void *)note);
                self->choice = 0xd3;
            }
            if (typed.text) {
                uint8_t users = typed.text[-1];
                if (users && users != 0xff) typed.text[-1] = users - 1;
                else CALL(Mem_Free, typed.text - 1);
            }
            drop_owned(&self->file_window);
            break;
        }
        case 0xd0: {
            update_and_draw_dialogs(dst);
            Panel *note = (Panel *)self->message_box.obj;
            if (note && note->state != PANEL_CLOSED) break;
            drop_owned(&self->message_box);
            enter_state(self, 3, 0);
            break;
        }
        case 0xd3: {
            update_and_draw_dialogs(dst);
            Panel *note = (Panel *)self->message_box.obj;
            if (note && note->state != PANEL_CLOSED) break;
            drop_owned(&self->message_box);
            enter_state(self, 6, 3);
            break;
        }
        }
        break;
    }
    }
}
