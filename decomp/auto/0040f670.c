#include "../types/direct_input.h"
#include "../types/game.h"
#include "../types/image_list.h"
#include "../types/pointer_glide.h"
#include "../types/registry.h"

/* builds the one Game object: screen, input, cursor, keys, saves, and the globals that point at them */
GAME_FN(0x40f670, THISCALL, void *, Game_Construct, (uint8_t *self)) {
    Game *game = (Game *)self;
    uint8_t string_alloc = 0;
    uint32_t temp_string[4];

    CALL(ThreadObject_Construct, self);
    game->vtbl2 = ADDR(MessageHandler_Vtable);
    CALL(Display_Construct, &game->display);

    game->main_window[0] = ADDR(MainWindow_Vtable);
    game->main_window[1] = (uint32_t)self;
    CALL(WindowHandlers_AddForCurrentThread, game->main_window);

    GameMouse *mouse = &game->mouse;
    CALL(MouseState_Construct, mouse);
    mouse->consumed = 0;
    mouse->wheel = 0;
    mouse->last_wheel = 0;
    mouse->next_wheel = 0;
    mouse->still_frames = 0;
    mouse->vtbl = ADDR(GameMouse_Vtable);
    Mouse_Object = mouse;
    CALL(Mouse_SetNoClip, mouse, 1);

    PointerGlide *pointer = (PointerGlide *)game->pointer;
    CALL(SoftCursor_Construct, pointer);
    CALL(Tween_Clear, &pointer->time);
    Layout *pictures = (Layout *)(game->pointer + 0x68);
    CALL(ImageList_Construct, pictures);
    CALL(Vector_ConstructWithAlloc, &pictures->name, &string_alloc);
    pictures->list.vtbl = ADDR(Layout_Vtable);
    CALL(ObjectList_Construct, game->pointer + 0xf4);
    FIELD(uint8_t, pointer, 0x10d) = 1;
    FIELD(uint32_t, pointer, 0) = ADDR(Pointer_Vtable);
    Pointer_Object = (uint32_t)pointer;
    pointer->moving = 0;
    pointer->stop_if_moved = 1;
    FIELD(uint32_t, pointer, 0x108) = 0;
    FIELD(uint8_t, pointer, 0x10c) = 0;
    CALL(SoftCursor_SetActive, pointer, 1);

    CALL(Transition_Construct, &game->stage);
    game->stage.vtbl = (ADDR(Keyboard_Vtable) + 0x4);
    CALL(GameKeys_Construct, game->keys);

    FIELD(uint32_t, game->keyboard, 0x118) = 0;
    FIELD(uint8_t, game->keyboard, 0x120) = 0;
    FIELD(uint8_t, game->keyboard, 0x121) = 0;
    FIELD(uint8_t, game->keyboard, 0x122) = 0;
    FIELD(uint32_t, game->keyboard, 0x124) = 0;
    FIELD(uint32_t, game->keyboard, 0) = ADDR(Keyboard_Vtable);
    Keyboard_Object = (DirectKeyboard *)game->keyboard;
    FIELD(uint8_t, game->keyboard, 0x114) = 0;
    FIELD(uint32_t, game->keyboard, 0xc) = 0;
    FIELD(uint32_t, game->keyboard, 0x11c) = 0;
    CALL(WindowHandlers_AddForCurrentThread, game->keyboard);

    CALL(GameObj_GetSelf, &game->unknown_f34);

    Registry *registry = (Registry *)game->registry;
    String *root = (String *)registry;          /* the registry starts with its root key's name */
    root->alloc = string_alloc;
    CALL(String_Tidy, root, 0);
    CALL(Vector_Construct, &registry->keys);
    Registry_Instance = registry;
    CALL(String_Construct, temp_string, STR(0x5eb64c, "SOFTWARE\\KONAMI\\Yu-Gi-Oh! Power Of Chaos"), &string_alloc);
    CALL(String_AssignValue, root, temp_string[0], temp_string[1], temp_string[2], temp_string[3]);

    game->codec = ADDR(Codec_Vtable);
    Cipher_Object = (uint32_t)&game->codec;
    FIELD(uint8_t, game->run_stamp, 4) = 1;
    game->run_stamp[2] = 0;
    game->run_stamp[0] = ADDR(RunStamp_Vtable);
    RunStamp_Instance = (uint32_t)game->run_stamp;

    DeckStore *deck_store = &game->deck_store;
    CALL(Vector_Construct, &deck_store->entries);
    CALL(Buffer_Construct, &deck_store->buffer);
    CALL(SaveFile_Construct, &deck_store->save);
    CALL(Vector_ConstructWithAlloc, (uint8_t *)&deck_store->name, &string_alloc);
    DeckStore_Instance = deck_store;
    CALL(DeckStore_Reset, deck_store);

    CALL(NetPeer_Construct, game->session_manager);
    game->vtbl = ADDR(Game_Vtable);
    game->vtbl2 = (ADDR(Rand_BaseVtable) + 0x8);
    Game_Instance = game;
    game->unknown_1068 = 1;
    CALL(WindowHandlers_AddForCurrentThread, self ? (uint32_t)&game->vtbl2 : 0);
    return self;
}
