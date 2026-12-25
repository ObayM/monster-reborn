#include "../pictures.h"

/* a step of the title screen: the menus, the network game's windows, and what comes after */
#define RESULT_SCREEN_STATE FIELD(uint32_t, self, 0x10)
#define RESULT_SCREEN_TIME FIELD(int, self, 0x14)
#define RESULT_SCREEN_HOLD(held, made) do { uint8_t *held_ = held; uint32_t made_ = made; CALL_THIS(VIRTUAL(held_, 4), held_); \
    if (made_) FIELD(uint32_t, held_, 4) = made_, FIELD(void *, held_, 0xc) = held_, FIELD(void *, held_, 8) = held_; } while (0)
#define RESULT_SCREEN_DROP(held) CALL_THIS(VIRTUAL(held, 4), held)

struct string { uint32_t made, text, length, room; };

static uint32_t new_room(uint32_t mouse)
{
    char unused[3] = { 0 };
    uint8_t *p = (uint8_t *)(uintptr_t)CALL(Mem_Alloc, 0xfec);
    if (!p) return 0;
    CALL(Panel_Construct, p);
    CALL(ScrollBar_Construct, p + 0xf0);
    CALL(Surface_Construct, p + 0x1e0);
    FIELD(uint32_t, p, 0x264) = 0;
    FIELD(uint32_t, p, 0x268) = -1;
    CALL(Vector_ConstructWithAlloc, p + 0x274, &unused[0]);
    CALL(Vector_ConstructWithAlloc, p + 0x288, &unused[1]);
    CALL(Vector_ConstructWithAlloc, p + 0x298, &unused[2]);
    CALL(TextInput_Construct, p + 0x2a8);
    CALL(Vector_Construct, p + 0xdc4);
    CALL(SharedRef_ConstructTextStyle, p + 0xdd4, 0, 0);
    CALL(SharedRef_ConstructTextStyle, p + 0xde4, 0, 0);
    CALL(Button_Construct, p + 0xdf4);
    CALL(Button_Construct, p + 0xebc);
    CALL(TextStyle_ConstructHolder, p + 0xf84);
    CALL(TextStyle_ConstructHolder, p + 0xf98);
    CALL(SharedRef_ConstructQuestionWindow, p + 0xfb4, 0, 0);
    CALL(SharedRef_ConstructNoticeWindow, p + 0xfc4, 0, 0);
    CALL(SharedRef_ConstructPanel, p + 0xfd4, 0, 0);
    FIELD(uint32_t, p, 0x9c) = mouse;
    FIELD(uint32_t, p, 0xfe8) = 0;
    FIELD(uint32_t, p, 0) = ADDR(ListScreen_Vtable);
    FIELD(uint32_t, p, 0x284) = 0;
    FIELD(uint32_t, p, 0xfe4) = 1;
    return (uint32_t)(uintptr_t)p;
}

GAME_FN(0x447000, THISCALL, void, ResultScreen_Update, (uint8_t *self, uint32_t dst))
{
    uint32_t base = guest_frame(), p, made;
    struct string *top = (struct string *)(uintptr_t)base;
    uint8_t *window;
    char unused[2] = { 0 };
    switch (RESULT_SCREEN_STATE) {
    case 0:
        RESULT_SCREEN_STATE = CALL(Net_IsLost) ? 7 : 1;
        RESULT_SCREEN_TIME = 0;
        break;
    case 1:
        CALL_THIS(AT_ResultScreen_RecordDuel, self);
        RESULT_SCREEN_STATE = Duel_Seats & 0x40 ? 5 : 2;
        RESULT_SCREEN_TIME = 0;
        break;
    case 2:
        window = self + 0xd0;
        if (!RESULT_SCREEN_TIME++) {
            p = CALL(Mem_Alloc, 0x288);
            made = p ? CALL(QuestionWindow_Construct, p, 1, (uint32_t)Mouse_Object, 0x190, 0x1cc) : 0;
            RESULT_SCREEN_HOLD(window, made);
        }
        p = FIELD(uint32_t, window, 4);
        if (FIELD(uint32_t, p, 0xc4) != 4) break;
        RESULT_SCREEN_STATE = FIELD(uint32_t, p, 0x280) ? 5 : 3;
        RESULT_SCREEN_TIME = 0;
        RESULT_SCREEN_DROP(window);
        break;
    case 3:
        window = self + 0xf0;
        if (!RESULT_SCREEN_TIME++) {
            made = new_room((uint32_t)Mouse_Object);
            RESULT_SCREEN_HOLD(window, made);
            struct string name;
            FIELD(uint8_t, &name, 0) = (uint8_t)dst;
            CALL(String_Tidy, &name, 0);
            CALL(String_AssignN, &name, STR(0x5ebb04, "*.ydr"), __builtin_strlen((char *)STR(0x5ebb04, "*.ydr")));
            guest_shift(-0x18);
            CALL(String_Construct, base - 0x18, 0x5ebb00, &unused[0]);
            guest_shift(-0x10);
            CALL(String_CopyConstruct, base - 0x28, &name);
            guest_shift(-4);
            p = CALL(SharedRef_GetObject, window);
            guest_shift(0x2c);
            struct string a = FIELD(struct string, base, -0x28), b = FIELD(struct string, base, -0x18);
            CALL(ListScreen_Open, p, 4, a.made, a.text, a.length, a.room, b.made, b.text, b.length, b.room, 0x190, 0x12c);
            p = FIELD(uint32_t, window, 4);
            FIELD(uint32_t, p, 0xc0) = 0;
            FIELD(uint32_t, p, 0xc4) = 1;
            CALL(String_Tidy, &name, 1);
        }
        if (FIELD(uint32_t, FIELD(uint32_t, window, 4), 0xc4) != 4) break;
        RESULT_SCREEN_STATE = 5;
        RESULT_SCREEN_TIME = 0;
        if (!FIELD(uint32_t, FIELD(uint32_t, window, 4), 0xfe4)) {
            struct string text;
            guest_shift(-4);
            p = CALL(SharedRef_GetObject, window);
            guest_shift(4);
            p = CALL(ListScreen_GetFilePath, p, &text);
            guest_shift(-0x10);
            CALL(String_ConcatCStr, base - 0x10, p, STR(0x5ebaf8, ".ydr"));
            p = CALL(DeckFile_GetCurrent);
            guest_shift(0x10);
            struct string a = FIELD(struct string, base, -0x10);
            made = CALL(DeckStore_SaveReplay, p, a.made, a.text, a.length, a.room);
            CALL(String_Tidy, &text, 1);
            if (made) {
                RESULT_SCREEN_STATE = 4;
                RESULT_SCREEN_TIME = 0;
            }
        }
        RESULT_SCREEN_DROP(window);
        break;
    case 4:
        window = self + 0xe0;
        if (!RESULT_SCREEN_TIME++) {
            p = CALL(Mem_Alloc, 0x348);
            made = 0;
            if (p) {
                guest_shift(-0x18);
                uint32_t title = CALL(Dialog_Text, 0x102c);
                CALL(String_Construct, base - 0x18, title, &unused[1]);
                made = CALL(Mouse_Get);
                guest_shift(0x18);
                struct string a = FIELD(struct string, base, -0x18);
                made = CALL(WarningWindow_Construct, p, made, a.made, a.text, a.length, a.room, 0x190, 0x12c);
            }
            RESULT_SCREEN_HOLD(window, made);
        }
        if (FIELD(uint32_t, FIELD(uint32_t, window, 4), 0xc4) != 4) break;
        RESULT_SCREEN_STATE = 3;
        RESULT_SCREEN_TIME = 0;
        RESULT_SCREEN_DROP(window);
        break;
    case 5:
        if (!RESULT_SCREEN_TIME++ && CALL(Duel_IsMatch)) {
            self[0x40] = 1;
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
            CALL(Vector_PushSharedRef, self + 0x1c, p);
        }
        if ((uint8_t)CALL(EffectList_AnyBusy, self + 0x18)) break;
        RESULT_SCREEN_STATE = 6;
        RESULT_SCREEN_TIME = 0;
        break;
    case 6:
        if (!(Duel_Seats & 0x40) && Match_Result == 1 && !CALL(Duel_IsNetGame)) {
            if (RESULT_SCREEN_TIME == 0) {
                self[0x40] = 1;
                if (!(uint8_t)CALL_THIS(VIRTUAL(self + 0x2c, 4), self + 0x2c)) RESULT_SCREEN_TIME++;
                break;
            }
            if (RESULT_SCREEN_TIME == 1) {
                uint32_t held[4];
                RESULT_SCREEN_TIME = 2;
                p = CALL(Mem_Alloc, 0x564);
                made = p ? CALL(Prize_Construct, p) : 0;
                CALL(SharedRef_InitEffect, held, 0, 0);
                CALL(SharedRef_Set, held, made);
                CALL(Vector_InsertEffectRef, self + 0x1c, FIELD(uint32_t, self, 0x24), held);
                CALL(SharedRef_DestructEffect, held);
                break;
            }
            if (RESULT_SCREEN_TIME != 2) break;
            uint32_t each = FIELD(uint32_t, self, 0x20);
            for (; each != FIELD(uint32_t, self, 0x24); each += 0x10) {
                p = FIELD(uint32_t, each, 4);
                if ((uint8_t)CALL_THIS(VIRTUAL(p, 4), p)) goto draw;
            }
        }
        RESULT_SCREEN_STATE = 8;
        RESULT_SCREEN_TIME = 0;
        break;
    case 7:
        p = (uint32_t)Mouse_Object;
        if (!(uint8_t)CALL_THIS(VIRTUAL(p, 0x2c), p) && !(uint8_t)CALL(Keys_IsPressed, (uint32_t)Keys_Object, 6)) break;
        RESULT_SCREEN_STATE = 8;
        RESULT_SCREEN_TIME = 0;
        break;
    }
draw:
    CALL(ScreenObject_UpdateAll, 1);
    uint32_t screen = whole_screen((uint8_t *)(uintptr_t)((uint32_t)Game_Instance + 0x3b0));
    DRAW_PART(dst, screen, 0, 0, 0, 0);
    CALL(ScreenObject_DrawAll, dst, 1);
    if (RESULT_SCREEN_STATE != 8) return;

    CALL(NetPeer_Disconnect);
    uint32_t wipe = FIELD(uint32_t, self, 0xc) + 0x38c;
    if (!FIELD(uint32_t, wipe, 0x18)) {
        CALL(SharedRef_Set, wipe + 0x14, CALL(Surface_MakeNew));
        CALL_THIS(VIRTUAL(FIELD(uint32_t, wipe, 0x18), 0x68), FIELD(uint32_t, wipe, 0x18), 800, 600, 0);
        FIELD(uint8_t, FIELD(uint32_t, wipe, 0x18), 0x7a) = 1;
    }
    screen = FIELD(uint32_t, wipe, 0x18);
    DRAW_PART(screen, dst, 0, 0, 0, 0);
    CALL(Transition_Start, FIELD(uint32_t, self, 0xc) + 0x38c, 0x2a, 0x10, 0, 0x100);
    uint32_t game = FIELD(uint32_t, self, 4), chosen = Duel_Mode;
    if (chosen == 3) CALL_THIS(VIRTUAL(game, 0), game, 2);
    else if (chosen == 1 && !Match_Result) CALL_THIS(VIRTUAL(game, 0), game, 10);
    else if (chosen < 2) {
        BustUpScreen_Kind = 1;
        BustUpScreen_NextScene = 2;
        CALL_THIS(VIRTUAL(game, 0), game, 6);
    }
}
