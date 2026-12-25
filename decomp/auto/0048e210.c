#include "../types/keys.h"
#include "../types/surface.h"

/* Draws the tutorial menu and starts the chosen lesson, or opens the lesson list. */
GAME_FN(0x48e210, THISCALL, void, TutorialMenu_Update, (uint32_t self, uint32_t surface)) {
    uint32_t vtbl;
    uint32_t result;
    int32_t selected;
    int32_t item_count;

    if (FIELD(int32_t, self, 0x14) < 0x100) {
        CALL_STD(AT_TutorialMenu_DoNothing, surface);
        return;
    }

    CALL(TutorialMenu_HitTest, self);
    CALL(TutorialMenu_HandleKeys, self);
    CALL(ScreenObject_UpdateAll, 1);

    vtbl = FIELD(uint32_t, self, 0xa8);
    result = CALL_THIS(FIELD(uint32_t, vtbl, 4), self + 0xa8);
    FIELD(uint32_t, self, 0x190) = result & 0xff;

    vtbl = FIELD(uint32_t, surface, 0);
    result = CALL(ImageList_Get, self + 0x1c, 0);
    CALL_THIS(FIELD(uint32_t, vtbl, SURFACE_DRAW), surface, result, 0, 0, 0, 0, 0);

    CALL(TutorialMenu_DrawItems, self, surface);
    CALL(ScreenObject_DrawAll, surface, 1);

    {
        uint32_t game = FIELD(uint32_t, self, 0xc);
        result = CALL(Keys_IsPressed, game + 0x410, KEY_CONFIRM);
    }

    if ((result & 0xff) == 0) {
        uint32_t game = FIELD(uint32_t, self, 0xc);
        vtbl = FIELD(uint32_t, game + 0x248, 0);
        result = CALL_THIS(FIELD(uint32_t, vtbl, 0x2c), game + 0x248);
    }
    if ((result & 0xff) == 0) {
        return;
    }

    selected = FIELD(int32_t, self, 0x10);
    item_count = FIELD(int32_t, self, 0x18);

    if (selected < 0 || selected >= item_count) {
        uint32_t game;
        uint32_t transition;

        if (selected != item_count) {
            return;
        }

        game = FIELD(uint32_t, self, 0xc);
        transition = game + 0x38c;

        if (FIELD(uint32_t, transition, 0x18) == 0) {
            uint32_t created = CALL(Surface_MakeNew);
            uint32_t backdrop_ref = transition + 0x14;

            vtbl = FIELD(uint32_t, backdrop_ref, 0);
            CALL_THIS(FIELD(uint32_t, vtbl, 4), backdrop_ref);

            if (created != 0) {
                FIELD(uint32_t, transition, 0x18) = created;
                FIELD(uint32_t, transition, 0x20) = backdrop_ref;
                FIELD(uint32_t, transition, 0x1c) = backdrop_ref;
            }

            {
                uint32_t backdrop = FIELD(uint32_t, transition, 0x18);
                vtbl = FIELD(uint32_t, backdrop, 0);
                CALL_THIS(FIELD(uint32_t, vtbl, SURFACE_CREATE_CLEARED), backdrop, 0x320, 0x258, 0);
                FIELD(uint8_t, FIELD(uint32_t, transition, 0x18), 0x7a) = 1;
            }
        }

        {
            uint32_t backdrop = FIELD(uint32_t, transition, 0x18);
            vtbl = FIELD(uint32_t, backdrop, 0);
            CALL_THIS(FIELD(uint32_t, vtbl, SURFACE_DRAW), backdrop, surface, 0, 0, 0, 0, 0);
        }

        game = FIELD(uint32_t, self, 0xc);
        CALL(Transition_Start, game + 0x38c, 0x4b, 0x10, 0, 0x100);

        {
            uint32_t scenes = FIELD(uint32_t, self, 4);
            vtbl = FIELD(uint32_t, scenes, 0);
            CALL_THIS(FIELD(uint32_t, vtbl, 0), scenes, 2);
        }
        return;
    }

    vtbl = FIELD(uint32_t, self, 0xa8);
    if ((CALL_THIS(FIELD(uint32_t, vtbl, 4), self + 0xa8) & 0xff) != 0) {
        return;
    }

    {
        uint32_t path_buffer[4] = {0, 0, 0, 0};
        uint8_t lesson_digit;
        uint32_t digit_arg;
        uint32_t path;
        uint32_t game;
        uint32_t layer;

        /* The original also seeds the string's spare first byte from the surface address. */
        *(uint8_t *)path_buffer = (uint8_t)surface;

        CALL(String_Tidy, (uint32_t)path_buffer, 0);
        CALL(String_AssignN, (uint32_t)path_buffer, STR(0x5ec89c, "Mege/y/file/tutorial"),
             __builtin_strlen((char *)STR(0x5ec89c, "Mege/y/file/tutorial")));

        lesson_digit = (uint8_t)(FIELD(uint8_t, self, 0x10) + 0x31);
        digit_arg = (surface & 0xffffff00u) | (uint32_t)lesson_digit;
        CALL(String_AppendFill, (uint32_t)path_buffer, 1, digit_arg);

        CALL(String_AppendN, (uint32_t)path_buffer, STR(0x5ebaf8, ".ydr"),
             __builtin_strlen((char *)STR(0x5ebaf8, ".ydr")));

        path = FIELD(uint32_t, (uint32_t)path_buffer, 4);
        if (path == 0) {
            path = ADDR(String_Empty);
        }
        CALL(Duel_SetUp, 6, path);

        game = FIELD(uint32_t, self, 0xc);
        layer = CALL(Stage_GetLayer, game + 0x38c, 1);
        vtbl = FIELD(uint32_t, layer, 0);
        CALL_THIS(FIELD(uint32_t, vtbl, SURFACE_DRAW), layer, surface, 0, 0, 0, 0, 0);

        game = FIELD(uint32_t, self, 0xc);
        CALL(Transition_Start, game + 0x38c, 0x13, 0x10, 0, 0x100);

        {
            uint32_t scenes = FIELD(uint32_t, self, 4);
            vtbl = FIELD(uint32_t, scenes, 0);
            CALL_THIS(FIELD(uint32_t, vtbl, 0), scenes, 3);
        }

        CALL(String_Tidy, (uint32_t)path_buffer, 1);
    }
}
