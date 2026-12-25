#include "../pictures.h"

typedef struct { uint8_t alloc, pad[3]; char *ptr; uint32_t len, res; } Str_48a150;

#define APP FIELD(uint8_t *, self, 0xc)
#define STATE FIELD(uint32_t, self, 0x10)
#define AFTER FIELD(uint32_t, self, 0x14)
#define TIMER FIELD(int, self, 0x18)
#define CHOICE FIELD(int, self, 0x20)
#define DIALOG (self + 0x1a4)
#define MESSAGE (self + 0x1b4)
#define WORDS(s) (s).w[0], (s).w[1], (s).w[2], (s).w[3]

typedef union { Str_48a150 s; uint32_t w[4]; } Arg_48a150;

static uint32_t length_48a150(const char *s)
{
    uint32_t n = 0;
    while (s[n]) n++;
    return n;
}

static void tidy_48a150(Str_48a150 *s, uint32_t freeing)
{
    CALL(String_Tidy, s, freeing);
}

static void text_48a150(Str_48a150 *s, uint8_t alloc, const char *text)
{
    s->alloc = alloc;
    tidy_48a150(s, 0);
    CALL(String_AssignN, s, text, length_48a150(text));
}

static void goto_48a150(uint8_t *self, uint32_t screen)
{
    uint32_t next = FIELD(uint32_t, self, 4);
    CALL_THIS(VIRTUAL(next, 0), next, screen);
}

static void enter_48a150(uint8_t *self, uint32_t state, uint32_t after)
{
    STATE = state;
    AFTER = after;
    TIMER = 0;
}

static void sound_48a150(uint32_t id)
{
    CALL(Sound_Play, id, 0);
}

static int pressed_48a150(uint8_t *self, uint32_t button)
{
    return (uint8_t)CALL(Keys_IsPressed, APP + 0x410, button);
}

static int key_48a150(uint8_t *self, uint32_t slot)
{
    uint8_t *keys = APP + 0x248;
    return (uint8_t)CALL_THIS(VIRTUAL(keys, slot), keys);
}

static void keep_48a150(uint8_t *self, uint32_t dst)
{
    uint32_t copy = CALL(Stage_GetLayer, APP + 0x38c, 1);
    DRAW_PART(copy, dst, 0, 0, 0, 0);
}

static void fade_48a150(uint8_t *self, uint32_t speed)
{
    CALL(Transition_Start, APP + 0x38c, speed, 0x10, 0, 0x100);
}

static uint32_t idle_48a150(void)
{
    uint32_t a = FIELD(uint32_t, (uint32_t)Keys_Object, 0x9f8);
    uint32_t b = FIELD(uint32_t, (uint32_t)Mouse_Object, 0x30);
    return a < b ? a : b;
}

static int saved_48a150(uint32_t which)
{
    Str_48a150 name;
    Str_48a150 *made = (Str_48a150 *)CALL(Deck_GetCpuFileName, &name);
    int found = CALL(Duel_SetUp, which, made->ptr ? made->ptr : (char *)ADDR(String_Empty));
    tidy_48a150(&name, 1);
    return found;
}

static void hold_48a150(uint8_t *link, uint32_t obj)
{
    CALL_THIS(VIRTUAL(link, 4), link);
    if (obj) {
        FIELD(uint32_t, link, 4) = obj;
        FIELD(void *, link, 0xc) = link;
        FIELD(void *, link, 8) = link;
    }
}

static void drop_48a150(uint8_t *link)
{
    CALL_THIS(VIRTUAL(link, 4), link);
}

/* the dialog window's constructor, written out at both places that open one; without a1 the first list is
 * set up in place */
static uint8_t *window_48a150(uint8_t *w, uint8_t *a1, uint8_t first, uint8_t *a2, uint8_t *a3)
{
    uint32_t input = (uint32_t)Mouse_Object;
    CALL(Panel_Construct, w);
    CALL(ScrollBar_ConstructBase, w + 0xf0);
    CALL(Layout_Construct, w + 0x154);
    FIELD(uint32_t, w, 0xf0) = (ADDR(InputRef_Vtable) + 0x8);
    CALL(Surface_Construct, w + 0x1e0);
    FIELD(uint32_t, w, 0x264) = 0;
    FIELD(int, w, 0x268) = -1;
    if (a1) {
        CALL(Vector_ConstructWithAlloc, w + 0x274, a1);
    } else {
        FIELD(uint32_t, w, 0x278) = 0;
        w[0x274] = first;
        FIELD(uint32_t, w, 0x27c) = 0;
        FIELD(uint32_t, w, 0x280) = 0;
    }
    CALL(Vector_ConstructWithAlloc, w + 0x288, a2);
    CALL(Vector_ConstructWithAlloc, w + 0x298, a3);
    CALL(TextInput_Construct, w + 0x2a8);
    CALL(Vector_Construct, w + 0xdc4);
    CALL(SharedRef_ConstructTextStyle, w + 0xdd4, 0, 0);
    CALL(SharedRef_ConstructTextStyle, w + 0xde4, 0, 0);
    CALL(Button_Construct, w + 0xdf4);
    CALL(Button_Construct, w + 0xebc);
    CALL(TextStyle_ConstructHolder, w + 0xf84);
    CALL(TextStyle_ConstructHolder, w + 0xf98);
    CALL(SharedRef_ConstructQuestionWindow, w + 0xfb4, 0, 0);
    CALL(SharedRef_ConstructNoticeWindow, w + 0xfc4, 0, 0);
    CALL(SharedRef_ConstructPanel, w + 0xfd4, 0, 0);
    FIELD(uint32_t, w, 0xfe8) = 0;
    FIELD(uint32_t, w, 0) = ADDR(ListScreen_Vtable);
    FIELD(uint32_t, w, 0x9c) = input;
    FIELD(uint32_t, w, 0x284) = 0;
    FIELD(uint32_t, w, 0xfe4) = 1;
    return w;
}

/* a message box showing the game's text number id */
static uint32_t message_48a150(uint32_t id, uint8_t alloc)
{
    uint8_t *mem = (uint8_t *)CALL(Mem_Alloc, 0x348);
    if (!mem) return 0;
    Arg_48a150 text;
    uint32_t words = CALL(Dialog_Text, id);
    CALL(String_Construct, &text, words, &alloc);
    uint32_t input = CALL(Mouse_Get);
    return CALL(WarningWindow_Construct, mem, input, WORDS(text), 0x190, 0x12c);
}

static void dialogs_48a150(uint32_t dst)
{
    CALL(ScreenObject_UpdateAll, 1);
    CALL(ScreenObject_DrawAll, dst, 1);
}

/* runs the title screen for one frame: intro, the menu and its slide-ins, the options, and the dialogs it opens */
GAME_FN(0x48a150, THISCALL, void, TitleScreen_Update, (uint8_t *self, uint32_t dst))
{
    int timer = TIMER += 4;
    switch (STATE) {
    case 0:
        if (timer == 8) sound_48a150(0x20000001);
        if (TIMER < 0x80) {
            int step = TIMER / 4;
            uint8_t *app = APP;
            uint32_t odd = step % 2 == 1;
            uint32_t pic = CALL(ImageList_Get, self + 0x24, 3);
            CALL(Transition_DrawProgress, dst, app + 0x38c, pic, step / 2 * 16, odd);
        } else {
            uint32_t pic = CALL(ImageList_Get, self + 0x24, 3);
            DRAW_PART(dst, pic, 0, 0, 0, 0);
            if (pressed_48a150(self, 6) || key_48a150(self, 0x2c)) {
                keep_48a150(self, dst);
                fade_48a150(self, 0x20);
                BustUpScreen_Kind = 0;
                BustUpScreen_NextScene = 7;
                saved_48a150(0);
                goto_48a150(self, 6);
            } else if (pressed_48a150(self, 0)) {
                uint8_t *part = FIELD(uint8_t *, APP, 4) + 4;
                CALL_THIS(VIRTUAL(part, 0x18), part);
            } else if (idle_48a150() > 0x1c2 && TIMER >= 0x788) {
                if (!saved_48a150(7)) {
                    keep_48a150(self, dst);
                    fade_48a150(self, 0x20);
                    goto_48a150(self, 3);
                }
            }
        }
        break;

    case 1:
        if (timer == 8) sound_48a150(0x20000001);
        if (TIMER < 0x100) {
            CALL(TitleScreen_DrawMenuSlide, self, dst, TIMER);
        } else {
            CALL(TitleScreen_DrawMenuSlide, self, dst, 0x100);
            int at = FIELD(int, FIELD(uint8_t *, self, 0x2c), 0x3c);
            int slide = TIMER * 4 - 0x400;
            uint32_t pic = CALL(ImageList_Get, self + 0x24, 7);
            CALL_THIS(VIRTUAL(dst, 0x18), dst, pic, at / 1000, at % 1000, slide, 0, 0, 0);
            if (TIMER == 0x13c) {
                CALL_THIS(VIRTUAL(self + 0x24, 0xc), self + 0x24, 5);
                Game_FrameCount = 0;
                enter_48a150(self, 2, 0);
                CALL(TitleScreen_MoveCursorToItem, self, 2, 0);
            }
        }
        break;

    case 2:
        CALL(TitleScreen_HitTestSubMenu, self);
        CALL(TitleScreen_HandleArrowKeys, self);
        CALL(TitleScreen_DrawMenuSlide, self, dst, 0x100);
        CALL(TitleScreen_DrawSubMenu, self, dst, CHOICE, 0x100);
        if (idle_48a150() > 0x1c2 && TIMER >= 0x708) {
            TIMER -= 0x4b0;
            if (!saved_48a150(7)) {
                keep_48a150(self, dst);
                fade_48a150(self, 0x20);
                goto_48a150(self, 3);
            }
        }
        if (CHOICE >= 0 && (pressed_48a150(self, 6) || key_48a150(self, 0x2c))) {
            sound_48a150(0x10000001);
            enter_48a150(self, 9, 0);
        } else if (pressed_48a150(self, 0)) {
            CHOICE = 4;
            sound_48a150(0x10000001);
            enter_48a150(self, 9, 0);
        }
        break;

    case 3:
        CALL(TitleScreen_HitTestSubMenu, self);
        CALL(TitleScreen_HandleArrowKeys, self);
        CALL(TitleScreen_DrawMenuSlide, self, dst, 0x100);
        CALL(TitleScreen_DrawSubMenu, self, dst, CHOICE, 0x100);
        if (pressed_48a150(self, 0x14) || key_48a150(self, 0x28)) {
            sound_48a150(0x10000002);
            enter_48a150(self, 5, 2);
        }
        if (CHOICE != 7 && CHOICE >= 0 && (pressed_48a150(self, 6) || key_48a150(self, 0x2c))) {
            sound_48a150(0x10000001);
            enter_48a150(self, 9, 0);
            uint32_t high = GAME_VAR(uint8_t, 0xa54db4);
            if (GAME_VAR(uint8_t, 0xa54db3) + high * 2 != GAME_VAR(uint8_t, 0xa54db2) + high * 2) {
                uint32_t file[5];
                Arg_48a150 name;
                CALL(Mutex_Construct, file);
                text_48a150(&name.s, ORIG_STACK(uint8_t, 0x13), (const char *)STR(0x5ebac4, "Yu-Gi-Oh! Power of Chaos!!"));
                CALL(Mutex_CreateAndWait, file, WORDS(name));
                CALL(Save_Reload);
                GAME_VAR(uint8_t, 0xa54db2) = GAME_VAR(uint8_t, 0xa54db3);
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
        CALL(TitleScreen_DrawSubMenu, self, dst, CHOICE, 0x100);
        if (pressed_48a150(self, 0x14) || key_48a150(self, 0x28)) {
            sound_48a150(0x10000002);
            enter_48a150(self, 6, 3);
        }
        if (CHOICE >= 0 && (pressed_48a150(self, 6) || key_48a150(self, 0x2c))) {
            sound_48a150(0x10000001);
            enter_48a150(self, 9, 0);
        }
        break;

    case 5:
    case 6: {
        CALL(TitleScreen_DrawMenuSlide, self, dst, 0x100);
        uint32_t after = AFTER;
        int in = (after == 3 ? TIMER : 0x20 - TIMER) * 8;
        int which = STATE == 6 || after == 4 ? -3 : -1;
        CALL(TitleScreen_DrawSubMenu, self, dst, which, 0x100 - in);
        CALL(TitleScreen_DrawSubMenu, self, dst, -2, in);
        if (TIMER == 0x20) {
            uint32_t to = AFTER;
            enter_48a150(self, to, 0);
            CALL(TitleScreen_MoveCursorToItem, self, to, 0);
        }
        break;
    }

    case 7: {
        CALL(TitleScreen_DrawMenuSlide, self, dst, 0x100);
        int in = (AFTER == 8 ? TIMER : 0x20 - TIMER) * 8;
        CALL(TitleScreen_DrawSubMenu, self, dst, -1, 0x100 - in);
        CALL(TitleScreen_DrawOptions, self, dst, -1, in);
        if (TIMER == 0x20) {
            uint32_t to = AFTER;
            enter_48a150(self, to, 0);
            CALL(TitleScreen_MoveCursorToItem, self, to, to == 8 ? 9 : 3);
        }
        break;
    }

    case 8: {
        uint8_t *slider = self + 0x13c;
        uint8_t moved = 0;
        if (timer == 4) {
            CALL(Save_Reload);
            FIELD(uint32_t, self, 0x190) = Save_Volume >> 4;
        }
        uint32_t before = CALL_THIS(VIRTUAL(slider, 0x2c), slider);
        CALL_THIS(VIRTUAL(slider, 0x34), slider);
        CHOICE = CALL(TitleScreen_HitTestOptions, self);
        CALL(TitleScreen_HandleArrowKeys, self);
        CALL(TitleScreen_DrawMenuSlide, self, dst, 0x100);
        CALL(TitleScreen_DrawOptions, self, dst, CHOICE, 0x100);
        CALL_THIS(VIRTUAL(slider, 0x14), slider, dst);
        if (pressed_48a150(self, 0x14) || key_48a150(self, 0x28)) {
            sound_48a150(0x10000002);
            moved = 1;
        }
        if (pressed_48a150(self, 6) || key_48a150(self, 0x2c)) {
            if (CHOICE >= 0) sound_48a150(0x10000001);
            int choice = CHOICE;
            switch (choice) {
            case 0:
                if (slider[0x3c]) FIELD(int, slider, 0x54) -= FIELD(int, slider, 0x54) > FIELD(int, slider, 0x58);
                break;
            case 1:
                if (slider[0x3c]) FIELD(int, slider, 0x54) += FIELD(int, slider, 0x54) < FIELD(int, slider, 0x5c);
                break;
            case 2: CALL(Game_ApplyDisplayMode, APP, 0); break;
            case 3:
            case 4: CALL(Game_ApplyDisplayMode, APP, 0x10); break;
            case 5: CALL(Game_ApplyDisplayMode, APP, 0x18); break;
            case 6: CALL(Game_ApplyDisplayMode, APP, 0x20); break;
            case 7:
            case 8: GAME_VAR(uint8_t, 0xa54db4) = choice == 7; break;
            case 9: Save_UseForbiddenList = !Save_UseForbiddenList; break;
            }
        }
        if (CALL_THIS(VIRTUAL(slider, 0x2c), slider) != before) {
            if (!Save_Volume) {
                Save_Volume = 1;
                CALL_THIS(AT_Audio_InitFiles, APP);
                CALL(Audio_SetVolumeStep, 0);
                CALL(Duel_CanViewAll, 0x80000100);
                sound_48a150(0x20000001);
            }
            uint32_t volume = CALL_THIS(VIRTUAL(slider, 0x2c), slider);
            CALL(Audio_SetVolumeStep, volume);
        }
        if (moved) {
            uint32_t file[5];
            Arg_48a150 name;
            Save_Volume = CALL_THIS(VIRTUAL(slider, 0x2c), slider) << 4;
            GAME_VAR(uint16_t, 0xa53cc8) = GAME_VAR(uint16_t, ADDR(Config_DisplayMode));
            CALL(Mutex_Construct, file);
            text_48a150(&name.s, moved, (const char *)STR(0x5ebac4, "Yu-Gi-Oh! Power of Chaos!!"));
            CALL(Mutex_CreateAndWait, file, WORDS(name));
            CALL_CDECL(0x5be090);
            CALL_THIS(0x54d660, file);
            if (!Save_Volume) CALL(Audio_Shutdown);
            text_48a150(&name.s, moved, (const char *)STR(0x5eb6dc, "deck.ydc"));
            uint32_t config = CALL(DeckFile_GetCurrent);
            if (CALL(DeckStore_LoadMyDeck, config, WORDS(name))) {
                keep_48a150(self, dst);
                fade_48a150(self, 0x1e);
                DeckEdit_NextScene = 2;
                goto_48a150(self, 8);
            } else {
                enter_48a150(self, 7, 2);
            }
            CALL(Mutex_Destruct, file);
        }
        break;
    }

    case 9: {
        CALL(TitleScreen_DrawMenuSlide, self, dst, 0x100);
        CALL(TitleScreen_DrawSubMenu, self, dst, CHOICE, 0x100);
        if (TIMER < 0x40) break;
        uint32_t choice = CHOICE;
        switch (choice) {
        case 0:
            enter_48a150(self, 5, 3);
            break;
        case 1:
            keep_48a150(self, dst);
            fade_48a150(self, 0x1e);
            DeckEdit_NextScene = 2;
            goto_48a150(self, 8);
            break;
        case 2:
            keep_48a150(self, dst);
            fade_48a150(self, 0x20);
            goto_48a150(self, 5);
            break;
        case 3:
            enter_48a150(self, 7, 8);
            break;
        case 4: {
            uint8_t *part = FIELD(uint8_t *, APP, 4) + 4;
            CALL_THIS(VIRTUAL(part, 0x18), part);
            break;
        }
        case 5:
        case 6: {
            uint32_t which = choice != 5 || CALL(Duel_CanViewAll);
            keep_48a150(self, dst);
            fade_48a150(self, 0x20);
            if (saved_48a150(which)) {
                DeckEdit_NextScene = 2;
                goto_48a150(self, 8);
            } else {
                BustUpScreen_Kind = 0;
                BustUpScreen_NextScene = 7;
                goto_48a150(self, 6);
            }
            break;
        }
        case 8: {
            uint8_t a1 = ORIG_STACK(uint8_t, 0x13), a2 = ORIG_STACK(uint8_t, 0x1b), a3 = ORIG_STACK(uint8_t, 0x1a);
            uint8_t t_alloc = ORIG_STACK(uint8_t, 0x2c);
            uint8_t *win = (uint8_t *)CALL(Mem_Alloc, 0xfec);
            if (win) win = window_48a150(win, &a1, 0, &a2, &a3);
            hold_48a150(DIALOG, (uint32_t)win);
            FIELD(uint32_t, FIELD(uint8_t *, DIALOG, 4), 0xc) = 0xbba;
            Str_48a150 extra;
            Arg_48a150 title, body;
            extra.alloc = a3;
            tidy_48a150(&extra, 0);
            const char *line = (const char *)STR(0x5ebb04, "*.ydr");
            uint32_t n = length_48a150(line);
            if ((uint8_t)CALL(String_Reserve, &extra, n, 1)) {
                for (uint32_t i = 0; i < n; i++) extra.ptr[i] = line[i];
                CALL(String_SetLength, &extra, n);
            }
            CALL(String_Construct, &title, 0x5ebb00, &t_alloc);
            CALL(String_CopyConstruct, &body, &extra);
            uint32_t target = CALL(SharedRef_GetObject, DIALOG);
            CALL(ListScreen_Open, target, 3, WORDS(body), WORDS(title), 0x190, 0x12c);
            uint8_t *box = FIELD(uint8_t *, DIALOG, 4);
            FIELD(uint32_t, box, 0xc0) = 0;
            FIELD(uint32_t, box, 0xc4) = 1;
            tidy_48a150(&extra, 1);
            CHOICE = 0x6c;
            break;
        }
        case 9:
            enter_48a150(self, 6, 4);
            break;
        case 10: {
            uint8_t *app = APP;
            if (!FIELD(uint32_t, app, 0x3a4)) {
                uint32_t made = CALL(Surface_MakeNew);
                CALL(SharedRef_Set, app + 0x3a0, made);
                uint32_t screen = FIELD(uint32_t, app, 0x3a4);
                CALL_THIS(VIRTUAL(screen, 0x68), screen, 800, 600, 0);
                FIELD(uint8_t, FIELD(uint32_t, app, 0x3a4), 0x7a) = 1;
            }
            DRAW_PART(FIELD(uint32_t, app, 0x3a4), dst, 0, 0, 0, 0);
            fade_48a150(self, 0x20);
            Arg_48a150 name;
            name.s.alloc = ORIG_STACK(uint8_t, 0x19);
            name.s.ptr = 0;
            name.s.len = name.s.res = 0;
            CALL(String_AssignN, &name.s, STR(0x5eb6dc, "deck.ydc"), length_48a150((const char *)STR(0x5eb6dc, "deck.ydc")));
            uint32_t config = CALL(DeckFile_GetCurrent);
            if (CALL(DeckStore_LoadMyDeck, config, WORDS(name))) {
                DeckEdit_NextScene = 0xb;
                goto_48a150(self, 8);
            } else {
                goto_48a150(self, 0xb);
            }
            break;
        }
        case 11: {
            uint8_t first = ORIG_STACK(uint8_t, 0x19), a2 = ORIG_STACK(uint8_t, 0x1a), a3 = ORIG_STACK(uint8_t, 0x1b);
            uint8_t t_alloc = ORIG_STACK(uint8_t, 0x2e), b_alloc = ORIG_STACK(uint8_t, 0x2f);
            uint8_t *win = (uint8_t *)CALL(Mem_Alloc, 0xfec);
            if (win) win = window_48a150(win, 0, first, &a2, &a3);
            hold_48a150(DIALOG, (uint32_t)win);
            FIELD(uint32_t, FIELD(uint8_t *, DIALOG, 4), 0xc) = 0xbba;
            Arg_48a150 title, body;
            CALL(String_Construct, &title, 0x5ebb00, &t_alloc);
            CALL(String_Construct, &body, 0x5ec678, &b_alloc);
            uint32_t target = CALL(SharedRef_GetObject, DIALOG);
            CALL(ListScreen_Open, target, 5, WORDS(body), WORDS(title), 0x190, 0x12c);
            uint8_t *box = FIELD(uint8_t *, DIALOG, 4);
            FIELD(uint32_t, box, 0xc0) = 0;
            FIELD(uint32_t, box, 0xc4) = 1;
            CHOICE = 0x6f;
            break;
        }
        case 0x6c: {
            dialogs_48a150(dst);
            uint8_t *box = FIELD(uint8_t *, DIALOG, 4);
            if (FIELD(uint32_t, box, 0xc4) != 4) break;
            if (FIELD(uint32_t, box, 0xfe4)) {
                enter_48a150(self, 3, 0);
                drop_48a150(DIALOG);
                break;
            }
            Str_48a150 typed, file;
            uint32_t got = CALL(ListScreen_GetFilePath, box, &typed);
            CALL(String_ConcatCStr, &file, got, STR(0x5ebaf8, ".ydr"));
            tidy_48a150(&typed, 1);
            int found = CALL(Duel_SetUp, 4, file.ptr ? file.ptr : (char *)ADDR(String_Empty));
            if (!found) {
                keep_48a150(self, dst);
                fade_48a150(self, 0x13);
                goto_48a150(self, 3);
            } else {
                uint32_t note = found == 10 ? message_48a150(0x102e, ORIG_STACK(uint8_t, 0x2b))
                                            : message_48a150(0x102d, ORIG_STACK(uint8_t, 0x19));
                hold_48a150(MESSAGE, note);
                CHOICE = 0xd0;
            }
            tidy_48a150(&file, 1);
            drop_48a150(DIALOG);
            break;
        }
        case 0x6f: {
            dialogs_48a150(dst);
            uint8_t *box = FIELD(uint8_t *, DIALOG, 4);
            if (FIELD(uint32_t, box, 0xc4) != 4) break;
            if (FIELD(uint32_t, box, 0xfe4)) {
                enter_48a150(self, 4, 0);
                drop_48a150(DIALOG);
                break;
            }
            Str_48a150 typed;
            CALL(ListScreen_GetFilePath, box, &typed);
            if (!CALL(DeckStore_OpenTrunkIn, typed.ptr ? typed.ptr : (char *)ADDR(String_Empty))) {
                Save_UseForbiddenList = 0;
                uint32_t screen = whole_screen(APP + 0x3a0);
                DRAW_PART(screen, dst, 0, 0, 0, 0);
                fade_48a150(self, 0x20);
                DeckEdit_NextScene = 0xb;
                goto_48a150(self, 8);
            } else {
                uint32_t note = message_48a150(0x1029, ORIG_STACK(uint8_t, 0x2d));
                hold_48a150(MESSAGE, note);
                CHOICE = 0xd3;
            }
            if (typed.ptr) {
                uint8_t shared = typed.ptr[-1];
                if (shared && shared != 0xff) typed.ptr[-1] = shared - 1;
                else CALL(Mem_Free, typed.ptr - 1);
            }
            drop_48a150(DIALOG);
            break;
        }
        case 0xd0: {
            dialogs_48a150(dst);
            uint8_t *note = FIELD(uint8_t *, MESSAGE, 4);
            if (note && FIELD(uint32_t, note, 0xc4) != 4) break;
            drop_48a150(MESSAGE);
            enter_48a150(self, 3, 0);
            break;
        }
        case 0xd3: {
            dialogs_48a150(dst);
            uint8_t *note = FIELD(uint8_t *, MESSAGE, 4);
            if (note && FIELD(uint32_t, note, 0xc4) != 4) break;
            drop_48a150(MESSAGE);
            enter_48a150(self, 6, 3);
            break;
        }
        }
        break;
    }
    }
}
