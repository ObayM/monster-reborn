#include "../types/tutorial.h"

/* Creates one of the 13 screens by number, stamps the owner pointer at offset 0xc and returns it */
GAME_FN(0x483500, THISCALL, uint32_t, SceneFactory_CreateScene, (uint32_t owner, uint32_t type)) {
    uint32_t result = 0;

    switch (type) {
    case SCREEN_INTRO: {
        IntroScreen *screen = (IntroScreen *)CALL(Mem_Alloc, sizeof(IntroScreen));
        if (screen) {
            screen->screen.unknown_08 = 0;
            screen->screen.game = 0;
            screen->screen.vtbl = ADDR(Screen_Vtable);
            CALL(Layout_Construct, &screen->pictures);
            screen->screen.vtbl = ADDR(IntroScreen_Vtable);
            result = (uint32_t)screen;
        }
        break;
    }
    case SCREEN_MOVIE: {
        MovieScreen *screen = (MovieScreen *)CALL(Mem_Alloc, sizeof(MovieScreen));
        if (screen) {
            screen->screen.unknown_08 = 0;
            screen->screen.game = 0;
            screen->screen.vtbl = ADDR(Screen_Vtable);
            CALL(MovieRef_Construct, &screen->movie);
            screen->screen.vtbl = ADDR(MovieScreen_Vtable);
            result = (uint32_t)screen;
        }
        break;
    }
    case SCREEN_TITLE: {
        TitleScreen *screen = (TitleScreen *)CALL(Mem_Alloc, sizeof(TitleScreen));
        if (screen) {
            screen->screen.unknown_08 = 0;
            screen->screen.game = 0;
            screen->screen.vtbl = ADDR(Screen_Vtable);
            CALL(Layout_Construct, &screen->pictures);
            CALL(Layout_Construct, &screen->options);
            CALL(VolumeSlider_Construct, &screen->volume);
            CALL(SharedRef_ConstructFileWindow, &screen->file_window, 0, 0);
            CALL(SharedRef_ConstructMessageBox, &screen->message_box, 0, 0);
            screen->screen.vtbl = ADDR(TitleScreen_Vtable);
            result = (uint32_t)screen;
        }
        break;
    }
    case SCREEN_DUEL: {
        uint8_t *screen = (uint8_t *)CALL(Mem_Alloc, 0x1348);
        if (screen) {
            result = CALL(DuelField_Construct, screen);
        }
        break;
    }
    case SCREEN_RESULT: {
        uint8_t *screen = (uint8_t *)CALL(Mem_Alloc, 0x100);
        if (screen) {
            CALL(Screen_Construct, screen);
            CALL(ObjectList_Construct, screen + 0x18);
            CALL(DuelEndBanner_Construct, screen + 0x2c);
            CALL(SharedRef_ConstructQuestionWindow, screen + 0xd0, 0, 0);
            CALL(SharedRef_ConstructMessageBox, screen + 0xe0, 0, 0);
            CALL(SharedRef_ConstructFileWindow, screen + 0xf0, 0, 0);
            *(uint32_t *)screen = ADDR(ResultScreen_Vtable);
            result = (uint32_t)screen;
        }
        break;
    }
    case SCREEN_TRUNK: {
        uint8_t *screen = (uint8_t *)CALL(Mem_Alloc, 0x450);
        if (screen) {
            CALL(Screen_Construct, screen);
            CALL(CardArt_ConstructBase, screen + 0x10);
            CALL(AlbumCardInfo_Construct, screen + 0x14);
            CALL(NumberFont_Construct, screen + 0x370, 0, 10);
            CALL(Layout_Construct, screen + 0x37c);
            CALL(IntArray_Construct, screen + 0x444);
            *(uint32_t *)screen = ADDR(TrunkScreen_Vtable);
            result = (uint32_t)screen;
        }
        break;
    }
    case SCREEN_BUST_UP: {
        uint8_t *screen = (uint8_t *)CALL(Mem_Alloc, 0x24);
        if (screen) {
            CALL(Screen_Construct, screen);
            CALL(ObjectList_Construct, screen + 0x10);
            *(uint32_t *)screen = ADDR(BustUpScreen_Vtable);
            result = (uint32_t)screen;
        }
        break;
    }
    case SCREEN_JANKEN: {
        uint8_t *screen = (uint8_t *)CALL(Mem_Alloc, 0x2bc);
        if (screen) {
            CALL(Screen_Construct, screen);
            CALL(Layout_Construct, screen + 0x10);
            CALL(Array_ConstructEach, screen + 0x104, 0xdc, 2, AT_TextSprite_Init, AT_TextSprite_Destruct);
            *(uint32_t *)screen = ADDR(JankenScreen_Vtable);
            result = (uint32_t)screen;
        }
        break;
    }
    case SCREEN_DECK_EDIT: {
        uint8_t *screen = (uint8_t *)CALL(Mem_Alloc, 0x61f4);
        if (screen) {
            result = CALL(DeckEdit_Construct, screen);
        }
        break;
    }
    case SCREEN_TUTORIAL_MENU: {
        TutorialMenu *screen = (TutorialMenu *)CALL(Mem_Alloc, sizeof(TutorialMenu));
        if (screen) {
            uint32_t vector_arg[4];
            CALL(Screen_Construct, screen);
            CALL(Layout_Construct, &screen->pictures);
            CALL(Balloon_Construct, &screen->balloon);
            CALL(TutorialBustUp_Construct, &screen->bust_up, 0);
            /* the vector was passed by value: its first word is the type, the rest are the caller's stack */
            vector_arg[0] = type;
            vector_arg[1] = ORIG_STACK(uint32_t, 0x20);
            vector_arg[2] = ORIG_STACK(uint32_t, 0x24);
            vector_arg[3] = ORIG_STACK(uint32_t, 0x28);
            CALL(Vector_ConstructWithAlloc, &screen->unknown_220, vector_arg);
            screen->screen.vtbl = ADDR(TutorialMenu_Vtable);
            result = (uint32_t)screen;
        }
        break;
    }
    case SCREEN_SIDE_DECK: {
        uint8_t *screen = (uint8_t *)CALL(Mem_Alloc, 0x1210);
        if (screen) {
            result = CALL(SideDeckScreen_Construct, screen);
        }
        break;
    }
    case SCREEN_LAN: {
        uint8_t *screen = (uint8_t *)CALL(Mem_Alloc, 0xc08);
        if (screen) {
            result = CALL(LanScreen_Construct, screen);
        }
        break;
    }
    case SCREEN_ENDING: {
        uint8_t *screen = (uint8_t *)CALL(Mem_Alloc, 0xa4);
        if (screen) {
            result = CALL(EndingScreen_Construct, screen);
        }
        break;
    }
    default:
        result = 0;
        break;
    }

    *(uint32_t *)(result + 0xc) = *(uint32_t *)(owner + 4);
    return result;
}
