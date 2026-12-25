#include "../pictures.h"

/* a step of the title screen: the menus, the network game's windows, and what comes after */
#define STATE FIELD(uint32_t, self, 0x10)
#define TIME FIELD(int, self, 0x14)
#define HOLD(held, made) do { uint8_t *held_ = held; uint32_t made_ = made; CALL_THIS(VIRTUAL(held_, 4), held_); \
    if (made_) FIELD(uint32_t, held_, 4) = made_, FIELD(void *, held_, 0xc) = held_, FIELD(void *, held_, 8) = held_; } while (0)
#define DROP(held) CALL_THIS(VIRTUAL(held, 4), held)

struct string { uint32_t made, text, length, room; };

static uint32_t new_room(uint32_t mouse)
{
    char unused[3] = { 0 };
    uint8_t *p = (uint8_t *)(uintptr_t)CALL(new_54a1d0, 0xfec);
    if (!p) return 0;
    CALL(sub_461480, p);
    CALL(Ctor_4482d0, p + 0xf0);
    CALL(sub_4a9cc0, p + 0x1e0);
    FIELD(uint32_t, p, 0x264) = 0;
    FIELD(uint32_t, p, 0x268) = -1;
    CALL(sub_486050, p + 0x274, &unused[0]);
    CALL(sub_486050, p + 0x288, &unused[1]);
    CALL(sub_486050, p + 0x298, &unused[2]);
    CALL(sub_44e200, p + 0x2a8);
    CALL(sub_44c710, p + 0xdc4);
    CALL(ListNode_Init_448c20, p + 0xdd4, 0, 0);
    CALL(ListNode_Init_448c20, p + 0xde4, 0, 0);
    CALL(sub_447960, p + 0xdf4);
    CALL(sub_447960, p + 0xebc);
    CALL(RefWrapper_Ctor, p + 0xf84);
    CALL(RefWrapper_Ctor, p + 0xf98);
    CALL(ListNode_Init_448e30, p + 0xfb4, 0, 0);
    CALL(ListNode_Init_448ee0, p + 0xfc4, 0, 0);
    CALL(SharedRefNode_Init, p + 0xfd4, 0, 0);
    FIELD(uint32_t, p, 0x9c) = mouse;
    FIELD(uint32_t, p, 0xfe8) = 0;
    FIELD(uint32_t, p, 0) = 0x5dafbc;
    FIELD(uint32_t, p, 0x284) = 0;
    FIELD(uint32_t, p, 0xfe4) = 1;
    return (uint32_t)(uintptr_t)p;
}

GAME_FN(0x447000, THISCALL, void, Title_Step, (uint8_t *self, uint32_t dst))
{
    uint32_t base = guest_frame(), p, made;
    struct string *top = (struct string *)(uintptr_t)base;
    uint8_t *window;
    char unused[2] = { 0 };
    switch (STATE) {
    case 0:
        STATE = CALL(Net_IsLost) ? 7 : 1;
        TIME = 0;
        break;
    case 1:
        CALL_THIS(AT_sub_446df0, self);
        STATE = GAME_VAR(uint8_t, Duel_Seats) & 0x40 ? 5 : 2;
        TIME = 0;
        break;
    case 2:
        window = self + 0xd0;
        if (!TIME++) {
            p = CALL(new_54a1d0, 0x288);
            made = p ? CALL(UiObject_Init, p, 1, GAME_VAR(uint32_t, 0x5f33e0), 0x190, 0x1cc) : 0;
            HOLD(window, made);
        }
        p = FIELD(uint32_t, window, 4);
        if (FIELD(uint32_t, p, 0xc4) != 4) break;
        STATE = FIELD(uint32_t, p, 0x280) ? 5 : 3;
        TIME = 0;
        DROP(window);
        break;
    case 3:
        window = self + 0xf0;
        if (!TIME++) {
            made = new_room(GAME_VAR(uint32_t, 0x5f33e0));
            HOLD(window, made);
            struct string name;
            FIELD(uint8_t, &name, 0) = (uint8_t)dst;
            CALL(RefString_Release, &name, 0);
            CALL(String_AssignN, &name, STR(0x5ebb04, "*.ydr"), __builtin_strlen((char *)STR(0x5ebb04, "*.ydr")));
            guest_shift(-0x18);
            CALL(String_Construct, base - 0x18, 0x5ebb00, &unused[0]);
            guest_shift(-0x10);
            CALL(Str_CopyCtor, base - 0x28, &name);
            guest_shift(-4);
            p = CALL(sub_477c20, window);
            guest_shift(0x2c);
            struct string a = FIELD(struct string, base, -0x28), b = FIELD(struct string, base, -0x18);
            CALL(OpenMessage_470010, p, 4, a.made, a.text, a.length, a.room, b.made, b.text, b.length, b.room, 0x190, 0x12c);
            p = FIELD(uint32_t, window, 4);
            FIELD(uint32_t, p, 0xc0) = 0;
            FIELD(uint32_t, p, 0xc4) = 1;
            CALL(RefString_Release, &name, 1);
        }
        if (FIELD(uint32_t, FIELD(uint32_t, window, 4), 0xc4) != 4) break;
        STATE = 5;
        TIME = 0;
        if (!FIELD(uint32_t, FIELD(uint32_t, window, 4), 0xfe4)) {
            struct string text;
            guest_shift(-4);
            p = CALL(sub_477c20, window);
            guest_shift(4);
            p = CALL(BuildString_448220, p, &text);
            guest_shift(-0x10);
            CALL(String_ConcatCStr_404300, base - 0x10, p, STR(0x5ebaf8, ".ydr"));
            p = CALL(sub_447870);
            guest_shift(0x10);
            struct string a = FIELD(struct string, base, -0x10);
            made = CALL(sub_44aff0, p, a.made, a.text, a.length, a.room);
            CALL(RefString_Release, &text, 1);
            if (made) {
                STATE = 4;
                TIME = 0;
            }
        }
        DROP(window);
        break;
    case 4:
        window = self + 0xe0;
        if (!TIME++) {
            p = CALL(new_54a1d0, 0x348);
            made = 0;
            if (p) {
                guest_shift(-0x18);
                uint32_t title = CALL(Dialog_Text, 0x102c);
                CALL(String_Construct, base - 0x18, title, &unused[1]);
                made = CALL(sub_41c370);
                guest_shift(0x18);
                struct string a = FIELD(struct string, base, -0x18);
                made = CALL(sub_474680, p, made, a.made, a.text, a.length, a.room, 0x190, 0x12c);
            }
            HOLD(window, made);
        }
        if (FIELD(uint32_t, FIELD(uint32_t, window, 4), 0xc4) != 4) break;
        STATE = 3;
        TIME = 0;
        DROP(window);
        break;
    case 5:
        if (!TIME++ && CALL(Duel_IsMatch)) {
            self[0x40] = 1;
            p = CALL(new_54a1d0, 0xa8);
            if (p) {
                CALL(sub_45cf80, p, 1);
                FIELD(uint32_t, p, 0x10) = 0;
                FIELD(uint32_t, p, 0x14) = 0;
                FIELD(uint8_t, p, 0x18) = 1;
                CALL(sub_41ae80, p + 0x1c);
                FIELD(uint32_t, p, 0) = 0x5dafac;
                CALL(sub_413db0, p + 0x1c, STR(0x5ebae0, "duel/match/match.txt"));
                FIELD(uint32_t, p, 0xc) = 0x700;
            }
            CALL(sub_448c50, self + 0x1c, p);
        }
        if ((uint8_t)CALL(Container_AnyVirtualTrue, self + 0x18)) break;
        STATE = 6;
        TIME = 0;
        break;
    case 6:
        if (!(GAME_VAR(uint8_t, Duel_Seats) & 0x40) && GAME_VAR(uint32_t, 0x5f3254) == 1 && !CALL(Duel_IsNetGame)) {
            if (TIME == 0) {
                self[0x40] = 1;
                if (!(uint8_t)CALL_THIS(VIRTUAL(self + 0x2c, 4), self + 0x2c)) TIME++;
                break;
            }
            if (TIME == 1) {
                uint32_t held[4];
                TIME = 2;
                p = CALL(new_54a1d0, 0x564);
                made = p ? CALL(Object_Ctor_444eb0, p) : 0;
                CALL(ListNode_Init_40c3b0, held, 0, 0);
                CALL(SharedRef_Set, held, made);
                CALL(Vec16_Insert_40c3e0, self + 0x1c, FIELD(uint32_t, self, 0x24), held);
                CALL(SharedRef_Dtor_40c240, held);
                break;
            }
            if (TIME != 2) break;
            uint32_t each = FIELD(uint32_t, self, 0x20);
            for (; each != FIELD(uint32_t, self, 0x24); each += 0x10) {
                p = FIELD(uint32_t, each, 4);
                if ((uint8_t)CALL_THIS(VIRTUAL(p, 4), p)) goto draw;
            }
        }
        STATE = 8;
        TIME = 0;
        break;
    case 7:
        p = GAME_VAR(uint32_t, 0x5f33e0);
        if (!(uint8_t)CALL_THIS(VIRTUAL(p, 0x2c), p) && !(uint8_t)CALL(Keys_IsPressed, GAME_VAR(uint32_t, Keys_Object), 6)) break;
        STATE = 8;
        TIME = 0;
        break;
    }
draw:
    CALL(Objects_DispatchByMask, 1);
    uint32_t screen = whole_screen((uint8_t *)(uintptr_t)(GAME_VAR(uint32_t, 0x5f2fb8) + 0x3b0));
    DRAW_PART(dst, screen, 0, 0, 0, 0);
    CALL(ObjList_DispatchMasked, dst, 1);
    if (STATE != 8) return;

    CALL(sub_444230);
    uint32_t wipe = FIELD(uint32_t, self, 0xc) + 0x38c;
    if (!FIELD(uint32_t, wipe, 0x18)) {
        CALL(SharedRef_Set, wipe + 0x14, CALL(sub_54d760));
        CALL_THIS(VIRTUAL(FIELD(uint32_t, wipe, 0x18), 0x68), FIELD(uint32_t, wipe, 0x18), 800, 600, 0);
        FIELD(uint8_t, FIELD(uint32_t, wipe, 0x18), 0x7a) = 1;
    }
    screen = FIELD(uint32_t, wipe, 0x18);
    DRAW_PART(screen, dst, 0, 0, 0, 0);
    CALL(sub_55d4f0, FIELD(uint32_t, self, 0xc) + 0x38c, 0x2a, 0x10, 0, 0x100);
    uint32_t game = FIELD(uint32_t, self, 4), chosen = GAME_VAR(uint32_t, Duel_Mode);
    if (chosen == 3) CALL_THIS(VIRTUAL(game, 0), game, 2);
    else if (chosen == 1 && !GAME_VAR(uint32_t, 0x5f3254)) CALL_THIS(VIRTUAL(game, 0), game, 10);
    else if (chosen < 2) {
        GAME_VAR(uint32_t, 0x5f2fcc) = 1;
        GAME_VAR(uint32_t, 0x5f2fc8) = 2;
        CALL_THIS(VIRTUAL(game, 0), game, 6);
    }
}
