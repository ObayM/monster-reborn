#include "../types/card_tile.h"
#include "../types/deck_card_info.h"
#include "../types/deck_table.h"
#include "../types/deck_windows.h"
#include "../types/game.h"
#include "../pictures.h"
#include "../types/scene_stack.h"
#include "../types/screen.h"
#include "../types/trunk_panel.h"

typedef struct DeckEdit {
    Screen screen;              /* 0x0000 */
    Layout background;          /* 0x0010 */
    uint8_t unknown_9c[4];      /* 0x009c */
    DeckCardInfo card_info;     /* 0x00a0 */
    TrunkPanel trunk;           /* 0x048c */
    uint8_t surfaces[0x108];    /* 0x5254  two surfaces */
    int32_t window_opened;      /* 0x535c */
    uint8_t banned_notice;      /* 0x5360 */
    int32_t last_mouse_x;       /* 0x5364 */
    int32_t last_mouse_y;       /* 0x5368 */
    DeckTable table;            /* 0x536c */
    uint8_t unknown_5f64[0x14]; /* 0x5f64 */
    Button done;                /* 0x5f78 */
    Button export_deck;         /* 0x6040 */
    Button import_deck;         /* 0x6108 */
    int32_t still_frames;       /* 0x61d0 */
    WindowStack windows;        /* 0x61d4 */
} DeckEdit;
_Static_assert(offsetof(DeckEdit, window_opened) == 0x535c, "DeckEdit.window_opened");
_Static_assert(offsetof(DeckEdit, table) == 0x536c, "DeckEdit.table");
_Static_assert(offsetof(DeckEdit, done) == 0x5f78, "DeckEdit.done");
_Static_assert(offsetof(DeckEdit, windows) == 0x61d4, "DeckEdit.windows");

static void OpenWindow(DeckEdit *self, int32_t kind)
{
    CALL(WindowStack_Open, &self->windows, kind, 400, 300);
}

static void SaveDeckFile(void)
{
    uint32_t *name = (uint32_t *)(guest_frame() - 16);   /* a string passed by value */
    const char *text = (const char *)STR(0x5eb6dc, "deck.ydc");
    int32_t length = 0;
    while (text[length])
        length++;
    guest_shift(-16);
    *(uint8_t *)name = (uint8_t)(uintptr_t)name;
    name[1] = name[2] = name[3] = 0;
    CALL(String_AssignN, name, text, length);
    guest_shift(-4);
    uint32_t store = CALL(DeckFile_GetCurrent);
    guest_shift(20);
    CALL(DeckStore_SaveDeck, store, 0, name[0], name[1], name[2], name[3]);
}

/* draws the deck editor and moves it on: card details when the mouse rests, the buttons, and what was picked */
GAME_FN(0x46e540, THISCALL, void, DeckEdit_Frame, (uint8_t *self, uint32_t dst))
{
    DeckEdit *edit = (DeckEdit *)self;

    int32_t x, y;
    GameMouse *mouse = &((Game *)edit->screen.game)->mouse;
    VCALL(mouse, 4, &x, &y);
    if (!DeckTable_Current->anim_state && edit->last_mouse_x == x && edit->last_mouse_y == y) {
        if (edit->still_frames++ == 3 && DeckTable_PointedTile) {
            int32_t card = CALL(DeckEdit_GetIdleFilm, self);
            if (card > 0 && card < 0x45b && ((CardTile *)DeckTable_PointedTile)->base.active)
                VCALL(&edit->card_info, CARDINFO_SET_CARD, card >= 0x45a ? 0x45a : card);
        }
    } else {
        edit->still_frames = 0;
    }
    edit->last_mouse_x = x;
    edit->last_mouse_y = y;

    uint32_t windows = (uint32_t)edit->windows.windows.first;
    if (!windows || !(((uint32_t)edit->windows.windows.last - windows) & ~15u)) {
        uint32_t update = VIRTUAL(&edit->table, 0);
        edit->window_opened = 0;
        CALL_THIS(update, &edit->table);
        int32_t window = 0;
        if (edit->export_deck.clicked ||
            (uint8_t)CALL(Keys_IsPressed, ((Game *)edit->screen.game)->keys, 0x1c))
            window = WINDOW_EXPORT;
        else if (edit->import_deck.clicked ||
                 (uint8_t)CALL(Keys_IsPressed, ((Game *)edit->screen.game)->keys, 0x1e))
            window = WINDOW_IMPORT;
        if (window) {
            OpenWindow(edit, window);
            CALL(Sound_Play, 0x10000001, 0);
            edit->window_opened = 1;
        }
        if (!DeckTable_CardsMoving && !edit->table.anim_state)
            edit->done.enabled = edit->export_deck.enabled = edit->import_deck.enabled = 1;
    } else {
        edit->done.enabled = edit->export_deck.enabled = edit->import_deck.enabled = 0;
    }
    CALL(ScreenObject_UpdateAll, 1);
    CALL(DeckTable_PlaceNewBadges, &edit->table);
    if (edit->trunk.toggled) {
        int32_t *offsets = (int32_t *)edit->table.unknown_1c0;
        offsets[0] = offsets[1] = offsets[3] = 0;
        offsets[2] = edit->trunk.sliding == 1 ? -100 : 0;
        for (int32_t i = 0; i < 8; i++)
            offsets[4 + i] = offsets[i];
        CALL(DeckTable_LayoutDeckRows, &edit->table);
        edit->trunk.toggled = 0;
    }
    CALL(WindowStack_RemoveClosed, &edit->windows);

    struct rect part = { 0, 0, TrunkPanel_SlideX + 0x1d3, 600 };
    int i = 0;
    uint32_t background = picture(&edit->background, &i);
    DRAW_PART(dst, background, 0xd9, 0, &part, 0);
    CALL(ScreenObject_DrawAll, dst, 1);

    if (edit->done.clicked) {
        edit->done.clicked = 0;
        if (CALL(DeckTable_HasBadSize, DeckTable_Current)) {
            OpenWindow(edit, WINDOW_NOTICE_DECK_ERROR);
            CALL(Sound_Play, 0x10000003, 0);
        } else {
            CALL(DeckTable_StoreDeck, DeckTable_Current);
            if (!CALL(Save_IsReadOnly)) {
                CALL(CardAlbum_ReloadTrunk);
                SaveDeckFile();
            }
            uint32_t screen = whole_screen((uint8_t *)&((Game *)edit->screen.game)->stage.layers[1]);
            VCALL(screen, SURFACE_DRAW, dst, 0, 0, 0, 0, 0);
            CALL(Transition_Start, &((Game *)edit->screen.game)->stage, 0x13, 0x10, 0, 0x100);
            uint32_t scenes = edit->screen.scenes;
            VCALL(scenes, SCENESTACK_GO_TO, DeckEdit_NextScene);
            FIELD(uint8_t, Game_Instance, 0x389) = 1;
            CALL(Sound_Play, 0x10000001, 0);
            return;
        }
    }
    if (edit->banned_notice) {
        edit->banned_notice = 0;
        OpenWindow(edit, WINDOW_NOTICE_BANNED_2);
    }
}
