#include "../decomp.h"

/* Creates one of 13 game object types by index, stamps the owner pointer at offset 0xc and returns it */
GAME_FN(0x483500, THISCALL, uint32_t, SceneFactory_CreateScene, (uint32_t owner, uint32_t typeIdx)) {
    uint32_t obj;
    uint32_t result = 0;

    switch (typeIdx) {
    case 0:
        obj = CALL(Mem_Alloc, 0xa4);
        if (obj != 0) {
            *(uint8_t *)(obj + 8) = 0;
            *(uint32_t *)(obj + 0xc) = 0;
            *(uint32_t *)obj = ADDR(Screen_Vtable);
            CALL(Layout_Construct, obj + 0x18);
            *(uint32_t *)obj = ADDR(IntroScreen_Vtable);
            result = obj;
        }
        break;
    case 1:
        obj = CALL(Mem_Alloc, 0x1c);
        if (obj != 0) {
            *(uint8_t *)(obj + 8) = 0;
            *(uint32_t *)(obj + 0xc) = 0;
            *(uint32_t *)obj = ADDR(Screen_Vtable);
            CALL(MovieRef_Construct, obj + 0x10);
            *(uint32_t *)obj = ADDR(MovieScreen_Vtable);
            result = obj;
        }
        break;
    case 2:
        obj = CALL(Mem_Alloc, 0x1c4);
        if (obj != 0) {
            *(uint8_t *)(obj + 8) = 0;
            *(uint32_t *)(obj + 0xc) = 0;
            *(uint32_t *)obj = ADDR(Screen_Vtable);
            CALL(Layout_Construct, obj + 0x24);
            CALL(Layout_Construct, obj + 0xb0);
            CALL(VolumeSlider_Construct, obj + 0x13c);
            CALL(SharedRef_ConstructFileWindow, obj + 0x1a4, 0, 0);
            CALL(SharedRef_ConstructMessageBox, obj + 0x1b4, 0, 0);
            *(uint32_t *)obj = ADDR(TitleScreen_Vtable);
            result = obj;
        }
        break;
    case 3:
        obj = CALL(Mem_Alloc, 0x1348);
        if (obj != 0) {
            result = CALL(DuelField_Construct, obj);
        }
        break;
    case 4:
        obj = CALL(Mem_Alloc, 0x100);
        if (obj != 0) {
            CALL(Screen_Construct, obj);
            CALL(ObjectList_Construct, obj + 0x18);
            CALL(DuelEndBanner_Construct, obj + 0x2c);
            CALL(SharedRef_ConstructQuestionWindow, obj + 0xd0, 0, 0);
            CALL(SharedRef_ConstructMessageBox, obj + 0xe0, 0, 0);
            CALL(SharedRef_ConstructFileWindow, obj + 0xf0, 0, 0);
            *(uint32_t *)obj = ADDR(ResultScreen_Vtable);
            result = obj;
        }
        break;
    case 5:
        obj = CALL(Mem_Alloc, 0x450);
        if (obj != 0) {
            CALL(Screen_Construct, obj);
            CALL(CardArt_ConstructBase, obj + 0x10);
            CALL(AlbumCardInfo_Construct, obj + 0x14);
            CALL(NumberFont_Construct, obj + 0x370, 0, 10);
            CALL(Layout_Construct, obj + 0x37c);
            CALL(IntArray_Construct, obj + 0x444);
            *(uint32_t *)obj = ADDR(TrunkScreen_Vtable);
            result = obj;
        }
        break;
    case 6:
        obj = CALL(Mem_Alloc, 0x24);
        if (obj != 0) {
            CALL(Screen_Construct, obj);
            CALL(ObjectList_Construct, obj + 0x10);
            *(uint32_t *)obj = ADDR(BustUpScreen_Vtable);
            result = obj;
        }
        break;
    case 7:
        obj = CALL(Mem_Alloc, 0x2bc);
        if (obj != 0) {
            CALL(Screen_Construct, obj);
            CALL(Layout_Construct, obj + 0x10);
            CALL(Array_ConstructEach, obj + 0x104, 0xdc, 2, AT_TextSprite_Init, AT_TextSprite_Destruct);
            *(uint32_t *)obj = ADDR(JankenScreen_Vtable);
            result = obj;
        }
        break;
    case 8:
        obj = CALL(Mem_Alloc, 0x61f4);
        if (obj != 0) {
            result = CALL(DeckEdit_Construct, obj);
        }
        break;
    case 9:
        obj = CALL(Mem_Alloc, 0x230);
        if (obj != 0) {
            uint32_t src[4];
            CALL(Screen_Construct, obj);
            CALL(Layout_Construct, obj + 0x1c);
            CALL(Balloon_Construct, obj + 0xa8);
            CALL(TutorialBustUp_Construct, obj + 0x16c, 0);
            src[0] = typeIdx;
            src[1] = ORIG_STACK(uint32_t, 0x20);
            src[2] = ORIG_STACK(uint32_t, 0x24);
            src[3] = ORIG_STACK(uint32_t, 0x28);
            CALL(Vector_ConstructWithAlloc, obj + 0x220, (uint32_t)(uintptr_t)src);
            *(uint32_t *)obj = ADDR(TutorialMenu_Vtable);
            result = obj;
        }
        break;
    case 10:
        obj = CALL(Mem_Alloc, 0x1210);
        if (obj != 0) {
            result = CALL(SideDeckScreen_Construct, obj);
        }
        break;
    case 11:
        obj = CALL(Mem_Alloc, 0xc08);
        if (obj != 0) {
            result = CALL(LanScreen_Construct, obj);
        }
        break;
    case 12:
        obj = CALL(Mem_Alloc, 0xa4);
        if (obj != 0) {
            result = CALL(EndingScreen_Construct, obj);
        }
        break;
    default:
        result = 0;
        break;
    }

    *(uint32_t *)(uintptr_t)(result + 0xc) = *(uint32_t *)(uintptr_t)(owner + 4);
    return result;
}
