#include "../types/game.h"
#include "../types/list_screen.h"
#include "../pictures.h"
#include "../types/screen.h"

/* the screen after a duel (vtable ResultScreen_Vtable) */
typedef struct ResultScreen {
    Screen base;                /* 0x00 */
    uint32_t state;             /* 0x10 */
    int32_t time;               /* 0x14 */
    uint32_t effects_vtbl;      /* 0x18  an object list */
    Vector effects;             /* 0x1c  of SharedRef */
    uint8_t banner[0xa4];       /* 0x2c  the end of duel banner */
    SharedRef question;         /* 0xd0  to QuestionWindow */
    SharedRef warning;          /* 0xe0  to WarningWindow */
    SharedRef list;             /* 0xf0  to ListScreen */
} ResultScreen;

/* a String handed over by value, as its four words */
#define BY_VALUE(s) ((uint32_t *)&(s))[0], ((uint32_t *)&(s))[1], ((uint32_t *)&(s))[2], ((uint32_t *)&(s))[3]

#define HOLD(ref, object) do { uint8_t *ref_ = (uint8_t *)(ref); uint32_t object_ = object; CALL_THIS(VIRTUAL(ref_, 4), ref_); \
    if (object_) FIELD(uint32_t, ref_, 4) = object_, FIELD(void *, ref_, 0xc) = ref_, FIELD(void *, ref_, 8) = ref_; } while (0)

static uint32_t new_list_screen(uint32_t mouse) {
    char unused[3] = { 0 };
    ListScreen *list = (ListScreen *)(uintptr_t)CALL(Mem_Alloc, sizeof(ListScreen));
    if (!list) return 0;
    CALL(Panel_Construct, &list->panel);
    CALL(ScrollBar_Construct, list->scroll);
    CALL(Surface_Construct, &list->sheet);
    list->state = 0;
    list->chosen_row = -1;
    CALL(Vector_ConstructWithAlloc, &list->widths, &unused[0]);
    CALL(Vector_ConstructWithAlloc, &list->folder, &unused[1]);
    CALL(Vector_ConstructWithAlloc, &list->unknown_298, &unused[2]);
    CALL(TextInput_Construct, &list->name);
    CALL(Vector_Construct, &list->names);
    CALL(SharedRef_ConstructTextStyle, &list->style, 0, 0);
    CALL(SharedRef_ConstructTextStyle, &list->unknown_de4, 0, 0);
    CALL(Button_Construct, &list->ok);
    CALL(Button_Construct, &list->cancel);
    CALL(TextStyle_ConstructHolder, &list->list_text);
    CALL(TextStyle_ConstructHolder, &list->unknown_f98);
    CALL(SharedRef_ConstructQuestionWindow, &list->question, 0, 0);
    CALL(SharedRef_ConstructNoticeWindow, &list->notice, 0, 0);
    CALL(SharedRef_ConstructPanel, &list->warning, 0, 0);
    list->panel.mouse = mouse;
    list->focus = 0;
    list->panel.base.vtbl = ADDR(ListScreen_Vtable);
    list->held_frames = 0;
    list->unknown_fe4 = 1;
    return (uint32_t)(uintptr_t)list;
}

/* One frame of the screen after a duel: offers to save the replay, shows the banner of a match and the prize cards,
 * then leaves. */
GAME_FN(0x447000, THISCALL, void, ResultScreen_Update, (ResultScreen *self, uint32_t target))
{
    uint32_t base = guest_frame(), p, made;
    struct string *top = (struct string *)(uintptr_t)base;
    SharedRef *window;
    char unused[2] = { 0 };
    switch (self->state) {
    case 0:
        self->state = CALL(Net_IsLost) ? 7 : 1;
        self->time = 0;
        break;
    case 1:
        CALL_THIS(AT_ResultScreen_RecordDuel, self);
        self->state = Duel_Seats & 0x40 ? 5 : 2;
        self->time = 0;
        break;
    case 2:
        window = &self->question;
        if (!self->time++) {
            p = CALL(Mem_Alloc, 0x288);
            made = p ? CALL(QuestionWindow_Construct, p, 1, (uint32_t)Mouse_Object, 0x190, 0x1cc) : 0;
            HOLD(window, made);
        }
        p = FIELD(uint32_t, window, 4);
        if (FIELD(uint32_t, p, 0xc4) != 4) break;
        self->state = FIELD(uint32_t, p, 0x280) ? 5 : 3;
        self->time = 0;
        VCALL(window, 4);
        break;
    case 3:
        window = &self->list;
        if (!self->time++) {
            made = new_list_screen((uint32_t)Mouse_Object);
            HOLD(window, made);
            String name;
            name.alloc = (uint8_t)target;
            CALL(String_Tidy, &name, 0);
            CALL(String_AssignN, &name, STR(0x5ebb04, "*.ydr"), __builtin_strlen((char *)STR(0x5ebb04, "*.ydr")));
            guest_shift(-0x18);
            CALL(String_Construct, base - 0x18, 0x5ebb00, &unused[0]);
            guest_shift(-0x10);
            CALL(String_CopyConstruct, base - 0x28, &name);
            guest_shift(-4);
            p = CALL(SharedRef_GetObject, window);
            guest_shift(0x2c);
            String pattern = *(String *)(uintptr_t)(base - 0x28), folder = *(String *)(uintptr_t)(base - 0x18);
            CALL(ListScreen_Open, p, LIST_SCREEN_REPLAY_SAVE, BY_VALUE(pattern), BY_VALUE(folder), 0x190, 0x12c);
            p = FIELD(uint32_t, window, 4);
            FIELD(uint32_t, p, 0xc0) = 0;
            FIELD(uint32_t, p, 0xc4) = 1;
            CALL(String_Tidy, &name, 1);
        }
        if (FIELD(uint32_t, FIELD(uint32_t, window, 4), 0xc4) != 4) break;
        self->state = 5;
        self->time = 0;
        if (!FIELD(uint32_t, FIELD(uint32_t, window, 4), 0xfe4)) {
            String text;
            guest_shift(-4);
            p = CALL(SharedRef_GetObject, window);
            guest_shift(4);
            p = CALL(ListScreen_GetFilePath, p, &text);
            guest_shift(-0x10);
            CALL(String_ConcatCStr, base - 0x10, p, STR(0x5ebaf8, ".ydr"));
            p = CALL(DeckFile_GetCurrent);
            guest_shift(0x10);
            String path = *(String *)(uintptr_t)(base - 0x10);
            made = CALL(DeckStore_SaveReplay, p, BY_VALUE(path));
            CALL(String_Tidy, &text, 1);
            if (made) {
                self->state = 4;
                self->time = 0;
            }
        }
        VCALL(window, 4);
        break;
    case 4:
        window = &self->warning;
        if (!self->time++) {
            p = CALL(Mem_Alloc, 0x348);
            made = 0;
            if (p) {
                guest_shift(-0x18);
                uint32_t message = CALL(Dialog_Text, 0x102c);
                CALL(String_Construct, base - 0x18, message, &unused[1]);
                made = CALL(Mouse_Get);
                guest_shift(0x18);
                String message_text = *(String *)(uintptr_t)(base - 0x18);
                made = CALL(WarningWindow_Construct, p, made, BY_VALUE(message_text), 0x190, 0x12c);
            }
            HOLD(window, made);
        }
        if (FIELD(uint32_t, FIELD(uint32_t, window, 4), 0xc4) != 4) break;
        self->state = 3;
        self->time = 0;
        VCALL(window, 4);
        break;
    case 5:
        if (!self->time++ && CALL(Duel_IsMatch)) {
            self->banner[0x14] = 1;
            p = CALL(Mem_Alloc, 0xa8);
            if (p) {
                CALL(ScreenObject_Construct, p, 1);
                FIELD(uint32_t, p, 0x10) = 0;
                FIELD(uint32_t, p, 0x14) = 0;
                FIELD(uint8_t, p, 0x18) = 1;
                CALL(Layout_Construct, p + 0x1c);
                FIELD(uint32_t, p, 0) = ADDR(MatchBanner_Vtable);
                CALL(ImageList_LoadGameFile, p + 0x1c, STR(0x5ebae0, "duel/match/match.txt"));
                FIELD(uint32_t, p, 0xc) = 0x700;
            }
            CALL(Vector_PushSharedRef, &self->effects, p);
        }
        if ((uint8_t)CALL(EffectList_AnyBusy, &self->effects_vtbl)) break;
        self->state = 6;
        self->time = 0;
        break;
    case 6:
        if (!(Duel_Seats & 0x40) && Match_Result == 1 && !CALL(Duel_IsNetGame)) {
            if (self->time == 0) {
                self->banner[0x14] = 1;
                if (!(uint8_t)VCALL(self->banner, 4)) self->time++;
                break;
            }
            if (self->time == 1) {
                SharedRef held;
                self->time = 2;
                p = CALL(Mem_Alloc, 0x564);
                made = p ? CALL(Prize_Construct, p) : 0;
                CALL(SharedRef_InitEffect, &held, 0, 0);
                CALL(SharedRef_Set, &held, made);
                CALL(Vector_InsertEffectRef, &self->effects, self->effects.last, &held);
                CALL(SharedRef_DestructEffect, &held);
                break;
            }
            if (self->time != 2) break;
            uint8_t *each = self->effects.first;
            for (; each != self->effects.last; each += sizeof(SharedRef)) {
                p = (uint32_t)((SharedRef *)each)->obj;
                if ((uint8_t)CALL_THIS(VIRTUAL(p, 4), p)) goto draw;
            }
        }
        self->state = 8;
        self->time = 0;
        break;
    case 7:
        p = (uint32_t)Mouse_Object;
        if (!(uint8_t)CALL_THIS(VIRTUAL(p, 0x2c), p) && !(uint8_t)CALL(Keys_IsPressed, (uint32_t)Keys_Object, 6)) break;
        self->state = 8;
        self->time = 0;
        break;
    }
draw:
    CALL(ScreenObject_UpdateAll, 1);
    uint32_t screen = whole_screen((uint8_t *)(uintptr_t)((uint32_t)&((Game *)Game_Instance)->stage.layers[2]));
    DRAW_PART(target, screen, 0, 0, 0, 0);
    CALL(ScreenObject_DrawAll, target, 1);
    if (self->state != 8) return;

    CALL(NetPeer_Disconnect);
    uint32_t wipe = (uint32_t)&((Game *)self->base.game)->stage;
    if (!FIELD(uint32_t, wipe, 0x18)) {
        CALL(SharedRef_Set, wipe + 0x14, CALL(Surface_MakeNew));
        CALL_THIS(VIRTUAL(FIELD(uint32_t, wipe, 0x18), 0x68), FIELD(uint32_t, wipe, 0x18), 800, 600, 0);
        FIELD(uint8_t, FIELD(uint32_t, wipe, 0x18), 0x7a) = 1;
    }
    screen = FIELD(uint32_t, wipe, 0x18);
    DRAW_PART(screen, target, 0, 0, 0, 0);
    CALL(Transition_Start, (uint32_t)&((Game *)self->base.game)->stage, 0x2a, 0x10, 0, 0x100);
    uint32_t game = self->base.scenes, chosen = Duel_Mode;
    if (chosen == 3) CALL_THIS(VIRTUAL(game, 0), game, 2);
    else if (chosen == 1 && !Match_Result) CALL_THIS(VIRTUAL(game, 0), game, 10);
    else if (chosen < 2) {
        BustUpScreen_Kind = 1;
        BustUpScreen_NextScene = 2;
        CALL_THIS(VIRTUAL(game, 0), game, 6);
    }
}
