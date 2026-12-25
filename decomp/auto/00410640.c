#include "../decomp.h"

/* destructor for a large composite object (sets vtables, tears down members in reverse order) */
GAME_FN(0x410640, THISCALL, uint32_t, Game_Destruct, (uint8_t *self)) {
    uint8_t *esi = self;
    uint8_t *edi, *ebx;
    uint32_t local;

    FIELD(uint32_t, esi, 0) = ADDR(Game_Vtable);
    edi = esi + 8;
    FIELD(uint32_t, edi, 0) = (ADDR(Rand_BaseVtable) + 0x8);
    CALL(Audio_Shutdown);
    CALL(WindowHandlers_RemoveForCurrentThread, (uint32_t)(esi ? edi : (uint8_t *)0));
    CALL(NetPeer_Destruct, esi + 0xff8);
    edi = esi + 0xf68;
    CALL(String_Tidy, edi + 0x78, 1);
    ebx = edi + 0x34;
    FIELD(uint32_t, ebx, 0) = ADDR(SaveFile_Vtable);
    CALL(GameFile_Close, ebx);
    CALL(String_Tidy, ebx + 0x34, 1);
    CALL(GameFile_Destruct, ebx);
    CALL(Buffer_Destruct, edi + 0x14);
    CALL(Vector_DestroyAll, edi + 4);
    FIELD(uint32_t, esi, 0xf5c) = ADDR(RunStamp_Vtable);
    FIELD(uint32_t, esi, 0xf58) = ADDR(Codec_Vtable);
    CALL(Registry_Close, esi + 0xf38);
    CALL_THIS(AT_Trunk_BeforeAdd, esi + 0xf34);
    FIELD(uint32_t, esi, 0xe0c) = ADDR(Keyboard_Vtable);
    CALL(WindowHandlers_RemoveForCurrentThread, esi + 0xe0c);
    edi = esi + 0x410;
    CALL(Pad_Destruct, edi + 0x7e0);
    CALL(DirectKeyboard_Destruct, edi + 0x5cc);
    CALL(KeyBindings_Destruct, edi);
    edi = esi + 0x38c;
    FIELD(uint32_t, edi, 0) = ADDR(Transition_Vtable);
    ebx = edi + 0x70;
    FIELD(uint32_t, ebx, 0) = ADDR(SceneStackRef_Vtable);
    CALL(SharedRef_ReleaseSceneStack, ebx);
    FIELD(uint32_t, ebx, 0) = ADDR(BaseRef_Vtable);
    CALL(Slide_Destruct, edi + 0x48);
    CALL(Array_DestructEach, edi + 4, 0x10, 4, AT_SharedRef_DestructLayer);
    ebx = esi + 0x27c;
    FIELD(uint32_t, ebx, 0) = ADDR(Pointer_Vtable);
    edi = ebx + 0xf4;
    FIELD(uint32_t, edi, 0) = ADDR(ObjectList_Vtable);
    local = (uint32_t)edi;
    CALL(DwordMap_EraseKey, ADDR(ObjectList_Set), &local);
    CALL(Vector_DestroyAll, edi ? edi + 4 : (uint8_t *)0);
    edi = ebx + 0x68;
    CALL(String_Tidy, edi + 0x7c, 1);
    CALL(ImageList_Destruct, edi);
    CALL(SoftCursor_Destruct, ebx);
    FIELD(uint32_t, esi, 0x248) = ADDR(GameMouse_Vtable);
    CALL(MouseState_Destruct, esi + 0x248);
    FIELD(uint32_t, esi, 0x240) = ADDR(MainWindow_Vtable);
    CALL(WindowHandlers_RemoveForCurrentThread, esi + 0x240);
    CALL(Display_Destruct, esi + 0xc);
    return CALL(ThreadObject_Destruct, esi);
}
