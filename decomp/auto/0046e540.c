#include "../pictures.h"

/* draws the main menu and moves it on: a film when nobody touches the mouse for a while, the buttons, and what was picked */
#define GAME GAME_VAR(uint8_t *, ADDR(DeckTable_Current))
#define LATER(what) CALL(Sound_Play, what, 0)
#define ASK(what) CALL(WindowStack_Open, self + 0x61d4, what, 400, 300)
GAME_FN(0x46e540, THISCALL, void, DeckEdit_Frame, (uint8_t *self, uint32_t dst))
{
    int x, y;
    uint8_t *mouse = FIELD(uint8_t *, self, 0xc) + 0x248;
    CALL_THIS(VIRTUAL(mouse, 4), mouse, &x, &y);
    if (!FIELD(uint32_t, GAME, 0x1ac) && FIELD(int, self, 0x5364) == x && FIELD(int, self, 0x5368) == y) {
        if (FIELD(int, self, 0x61d0)++ == 3 && (uint32_t)DeckTable_PointedTile) {
            int film = CALL(DeckEdit_GetIdleFilm, self);
            if (film > 0 && film < 0x45b && FIELD(uint8_t, (uint32_t)DeckTable_PointedTile, 4))
                CALL_THIS(VIRTUAL(self + 0xa0, 0x24), self + 0xa0, film >= 0x45a ? 0x45a : film);
        }
    } else FIELD(int, self, 0x61d0) = 0;
    FIELD(int, self, 0x5364) = x;
    FIELD(int, self, 0x5368) = y;

    uint32_t from = FIELD(uint32_t, self, 0x61e8);
    if (!from || !((FIELD(uint32_t, self, 0x61ec) - from) & ~15u)) {
        uint32_t reset = VIRTUAL(self + 0x536c, 0);
        FIELD(uint32_t, self, 0x535c) = 0;
        CALL_THIS(reset, self + 0x536c);
        int question = 0;
        if (self[0x6104] || (uint8_t)CALL(Keys_IsPressed, FIELD(uint32_t, self, 0xc) + 0x410, 0x1c)) question = 2;
        else if (self[0x61cc] || (uint8_t)CALL(Keys_IsPressed, FIELD(uint32_t, self, 0xc) + 0x410, 0x1e)) question = 1;
        if (question) {
            ASK(question);
            LATER(0x10000001);
            FIELD(uint32_t, self, 0x535c) = 1;
        }
        if (!DeckTable_CardsMoving && !FIELD(uint32_t, self, 0x5518)) self[0x603b] = self[0x6103] = self[0x61cb] = 1;
    } else self[0x603b] = self[0x6103] = self[0x61cb] = 0;
    CALL(ScreenObject_UpdateAll, 1);
    CALL(DeckTable_PlaceNewBadges, self + 0x536c);
    if (self[0x594]) {
        uint32_t *params = (uint32_t *)(self + 0x552c);
        params[0] = params[1] = params[3] = 0;
        params[2] = FIELD(uint32_t, self, 0x58c) == 1 ? -100 : 0;
        for (int i = 0; i < 8; i++) params[4 + i] = params[i];
        CALL(DeckTable_LayoutDeckRows, self + 0x536c);
        self[0x594] = 0;
    }
    CALL(WindowStack_RemoveClosed, self + 0x61d4);

    struct rect part = { 0, 0, GAME_VAR(int, ADDR(TrunkPanel_SlideX)) + 0x1d3, 600 };
    int i = 0;
    uint32_t pic = picture(self + 0x10, &i);
    DRAW_PART(dst, pic, 0xd9, 0, &part, 0);
    CALL(ScreenObject_DrawAll, dst, 1);

    if (self[0x603c]) {
        self[0x603c] = 0;
        if (CALL(DeckTable_HasBadSize, GAME)) {
            ASK(3);
            LATER(0x10000003);
        } else {
            CALL(DeckTable_StoreDeck, GAME);
            if (!CALL(Save_IsReadOnly)) {
                CALL(CardAlbum_ReloadTrunk);
                uint32_t *name = (uint32_t *)(guest_frame() - 16);   /* a string passed by value */
                const char *text = (const char *)STR(0x5eb6dc, "deck.ydc");
                int n = 0;
                while (text[n]) n++;
                guest_shift(-16);
                *(uint8_t *)name = (uint8_t)(uintptr_t)name;
                name[1] = name[2] = name[3] = 0;
                CALL(String_AssignN, name, text, n);
                guest_shift(-4);
                uint32_t store = CALL(DeckFile_GetCurrent);
                guest_shift(20);
                CALL(DeckStore_SaveDeck, store, 0, name[0], name[1], name[2], name[3]);
            }
            uint8_t *owner = FIELD(uint8_t *, self, 0xc) + 0x38c, *held = owner + 0x14;
            if (!FIELD(uint32_t, held, 4)) {
                uint32_t made = CALL(Surface_MakeNew);
                CALL_THIS(VIRTUAL(held, 4), held);
                if (made) {
                    FIELD(uint32_t, held, 4) = made;
                    FIELD(void *, held, 0xc) = held;
                    FIELD(void *, held, 8) = held;
                }
                CALL_THIS(VIRTUAL(FIELD(uint32_t, held, 4), 0x68), FIELD(uint32_t, held, 4), 800, 600, 0);
                FIELD(uint8_t, FIELD(uint32_t, held, 4), 0x7a) = 1;
            }
            uint32_t screen = FIELD(uint32_t, held, 4);
            CALL_THIS(VIRTUAL(screen, 0xc), screen, dst, 0, 0, 0, 0, 0);
            CALL(Transition_Start, FIELD(uint32_t, self, 0xc) + 0x38c, 0x13, 0x10, 0, 0x100);
            uint32_t next = FIELD(uint32_t, self, 4);
            CALL_THIS(VIRTUAL(next, 0), next, DeckEdit_NextScene);
            FIELD(uint8_t, (uint32_t)Game_Instance, 0x389) = 1;
            LATER(0x10000001);
            return;
        }
    }
    if (self[0x5360]) {
        self[0x5360] = 0;
        ASK(0xb);
    }
}
