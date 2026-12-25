#include "../types/side_deck.h"

/* per-frame update and pending-state transition for the active game screen */
GAME_FN(0x4762b0, THISCALL, void, SideDeck_Update, (SideDeck *self, uint8_t *screen))
{
    uint32_t mouse[2] = {0, 0};
    uint32_t size[2] = {0, 0};
    uint32_t game, input, input_vtbl;
    DeckTable *table;

    game = self->game;
    input = game + 0x248;
    input_vtbl = *(uint32_t *)input;
    CALL_THIS(*(uint32_t *)(input_vtbl + 4), input, &mouse[0], &mouse[1]);

    table = DeckTable_Current;
    if (table->anim_state == 0 &&
        self->last_mouse_x == mouse[0] &&
        self->last_mouse_y == mouse[1]) {
        uint32_t still = self->still_frames;
        self->still_frames = still + 1;
        if (still == 3 || DeckTable_PointedTile != 0) {
            int32_t card = (int32_t)CALL(SideDeck_GetPointedCard, self);
            if (card > 0 && card < 0x45b) {
                if (FIELD(uint8_t, DeckTable_PointedTile, 4) != 0) {
                    if (card > 0x459) {
                        card = 0x45a;
                    }
                    VCALL(&self->card_info, CARDINFO_SET_CARD, card);
                }
            }
        }
    } else {
        self->still_frames = 0;
    }

    self->last_mouse_x = mouse[0];
    self->last_mouse_y = mouse[1];

    {
        uint8_t *first = self->windows.windows.first;
        if (first == 0 ||
            ((uint32_t)(self->windows.windows.last - first) & 0xfffffff0u) == 0) {
            VCALL(&self->table, 0);
            self->back.enabled = 1;
        } else {
            self->back.enabled = 0;
        }
    }

    CALL(ScreenObject_UpdateAll, 1);
    CALL(WindowStack_RemoveClosed, &self->windows);

    {
        uint32_t screen_vtbl = *(uint32_t *)screen;
        uint32_t rect[4] = {0, 0, 0x1d3, 0x258};
        Surface *backdrop = (Surface *)CALL(ImageList_Get, &self->background.list, 0);
        CALL_THIS(*(uint32_t *)(screen_vtbl + 0x0c), screen,
                  backdrop, 0xd9, 0, rect, 0, 0);

        Surface *side_picture = (Surface *)CALL(ImageList_Get, &self->background.list, 0x12);
        VCALL(side_picture, SURFACE_GET_SIZE, &size[0], &size[1]);

        Surface *side_picture2 = (Surface *)CALL(ImageList_Get, &self->background.list, 0x12);
        uint32_t draw_vtbl = *(uint32_t *)screen;
        CALL_THIS(*(uint32_t *)(draw_vtbl + 0x0c), screen,
                  side_picture2, 800u - size[0], 0, 0, 0, 0);
    }

    CALL(ScreenObject_DrawAll, screen, 1);

    if (self->back.clicked != 0) {
        DeckTable *checked_table;
        int32_t bad;

        self->back.clicked = 0;
        checked_table = DeckTable_Current;
        bad = (int32_t)CALL(DeckTable_HasBadSize, checked_table);

        if (bad == 0) {
            DeckTable *stored_table;
            uint32_t transition;
            Surface *snapshot, *snapshot2, *snapshot3;
            uint32_t app;

            stored_table = DeckTable_Current;
            CALL(DeckTable_StoreDeck, stored_table);
            transition = self->game + 0x38c;

            if (FIELD(uint32_t, transition, 0x18) == 0) {
                CALL(SharedRef_Set, (SharedRef *)(transition + 0x14),
                     (void *)(uintptr_t)CALL(Surface_MakeNew));

                snapshot = (Surface *)(uintptr_t)FIELD(uint32_t, transition, 0x18);
                VCALL(snapshot, SURFACE_CREATE_CLEARED, 800, 600, 0);

                snapshot2 = (Surface *)(uintptr_t)FIELD(uint32_t, transition, 0x18);
                snapshot2->keep_pixels = 1;
            }

            snapshot3 = (Surface *)(uintptr_t)FIELD(uint32_t, transition, 0x18);
            VCALL(snapshot3, SURFACE_DRAW, screen, 0, 0, 0, 0, 0);

            CALL(Transition_Start, self->game + 0x38c, 0x13, 0x10, 0, 0x100);

            CALL(Duel_SetUp, 2, 0);

            app = FIELD(uint32_t, self, 0x04);
            VCALL(app, 0, 7);

            FIELD(uint8_t, Game_Instance, 0x389) = 1;

            CALL(Sound_Play, 0x10000001, 0);
            return;
        }

        CALL(WindowStack_Open, &self->windows, WINDOW_NOTICE_SWAP_ERROR, 0x190, 0x12c);
        CALL(Sound_Play, 0x10000003, 0);
    }
}
