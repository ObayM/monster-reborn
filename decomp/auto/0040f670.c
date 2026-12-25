#include "../decomp.h"

/* constructor for a large game object (vtables at 0x0 and 0x8, many embedded sub-objects, registers several global pointers) */
GAME_FN(0x40f670, THISCALL, void *, Game_Construct, (uint8_t *self)) {
    uint8_t local_19 = 0;
    uint8_t *p;
    uint8_t *q;
    uint8_t *ebp = self + 8;
    uint32_t tmp[4];

    CALL(ThreadObject_Construct, self);
    FIELD(uint32_t, ebp, 0) = ADDR(MessageHandler_Vtable);
    CALL(Display_Construct, self + 0xc);

    p = self + 0x240;
    FIELD(uint32_t, p, 0) = ADDR(MainWindow_Vtable);
    FIELD(uint32_t, p, 4) = (uint32_t)self;
    CALL(WindowHandlers_AddForCurrentThread, p);

    q = self + 0x248;
    CALL(MouseState_Construct, q);
    FIELD(uint8_t, q, 0x20) = 0;
    FIELD(uint32_t, q, 0x24) = 0;
    FIELD(uint32_t, q, 0x28) = 0;
    FIELD(uint32_t, q, 0x2c) = 0;
    FIELD(uint32_t, q, 0x30) = 0;
    FIELD(uint32_t, q, 0) = ADDR(GameMouse_Vtable);
    Mouse_Object = (GameMouse *)((uint32_t)q);
    CALL(Mouse_SetNoClip, q, 1);

    q = self + 0x27c;
    CALL(SoftCursor_Construct, q);
    CALL(Tween_Clear, q + 0x54);
    p = q + 0x68;
    CALL(ImageList_Construct, p);
    CALL(Vector_ConstructWithAlloc, p + 0x7c, &local_19);
    FIELD(uint32_t, p, 0) = ADDR(Layout_Vtable);
    CALL(ObjectList_Construct, q + 0xf4);
    FIELD(uint8_t, q, 0x10d) = 1;
    FIELD(uint32_t, q, 0) = ADDR(Pointer_Vtable);
    Pointer_Object = (uint32_t)q;
    FIELD(uint8_t, q, 0x40) = 0;
    FIELD(uint8_t, q, 0x41) = 1;
    FIELD(uint32_t, q, 0x108) = 0;
    FIELD(uint8_t, q, 0x10c) = 0;
    CALL(SoftCursor_SetActive, q, 1);

    q = self + 0x38c;
    CALL(Transition_Construct, q);
    FIELD(uint32_t, q, 0) = 0x5da590;
    CALL(GameKeys_Construct, self + 0x410);

    p = self + 0xe0c;
    FIELD(uint32_t, p, 0x118) = 0;
    FIELD(uint8_t, p, 0x120) = 0;
    FIELD(uint8_t, p, 0x121) = 0;
    FIELD(uint8_t, p, 0x122) = 0;
    FIELD(uint32_t, p, 0x124) = 0;
    FIELD(uint32_t, p, 0) = ADDR(Keyboard_Vtable);
    Keyboard_Object = (DirectKeyboard *)((uint32_t)p);
    FIELD(uint8_t, p, 0x114) = 0;
    FIELD(uint32_t, p, 0xc) = 0;
    FIELD(uint32_t, p, 0x11c) = 0;
    CALL(WindowHandlers_AddForCurrentThread, p);

    CALL(GameObj_GetSelf, self + 0xf34);
    q = self + 0xf38;
    FIELD(uint8_t, q, 0) = local_19;
    CALL(String_Tidy, q, 0);
    CALL(Vector_Construct, q + 0x10);
    Registry_Instance = (Registry *)((uint32_t)q);
    CALL(String_Construct, tmp, STR(0x5eb64c, "SOFTWARE\\KONAMI\\Yu-Gi-Oh! Power Of Chaos"), &local_19);
    CALL(String_AssignValue, q, tmp[0], tmp[1], tmp[2], tmp[3]);

    p = self + 0xf58;
    FIELD(uint32_t, p, 0) = ADDR(Codec_Vtable);
    Cipher_Object = (uint32_t)p;
    p = self + 0xf5c;
    FIELD(uint8_t, p, 4) = 1;
    FIELD(uint32_t, p, 8) = 0;
    FIELD(uint32_t, p, 0) = ADDR(RunStamp_Vtable);
    RunStamp_Instance = (uint32_t)p;

    q = self + 0xf68;
    CALL(Vector_Construct, q + 4);
    CALL(Buffer_Construct, q + 0x14);
    CALL(SaveFile_Construct, q + 0x34);
    CALL(Vector_ConstructWithAlloc, q + 0x78, &local_19);
    DeckStore_Instance = (DeckStore *)((uint32_t)q);
    CALL(DeckStore_Reset, q);

    CALL(NetPeer_Construct, self + 0xff8);
    FIELD(uint32_t, self, 0) = ADDR(Game_Vtable);
    FIELD(uint32_t, ebp, 0) = 0x5da570;
    Game_Instance = (Game *)((uint32_t)self);
    FIELD(uint8_t, self, 0x1068) = 1;
    CALL(WindowHandlers_AddForCurrentThread, self ? (uint32_t)ebp : 0);
    return self;
}
