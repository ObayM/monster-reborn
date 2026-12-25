#include "../types/game.h"
#include "../types/game_file.h"
#include "../types/image_list.h"
#include "../types/net_peer.h"

/* destructor: resets each member's vtable, then tears every member down in reverse order */
GAME_FN(0x410640, THISCALL, uint32_t, Game_Destruct, (Game *self)) {
    uint32_t *second_base;
    DeckStore *store;
    GameFile *save;
    uint8_t *keys, *pointer;
    Stage *stage;
    SharedRef *script;
    uint32_t *object_list;
    uint32_t key;
    Layout *layout;

    self->vtbl = ADDR(Game_Vtable);
    second_base = &self->vtbl2;
    self->vtbl2 = ADDR(Rand_BaseVtable) + 0x8;
    CALL(Audio_Shutdown);
    CALL(WindowHandlers_RemoveForCurrentThread, (uint32_t)(self ? second_base : NULL));
    CALL(NetPeer_Destruct, (NetPeer *)self->session_manager);

    store = &self->deck_store;
    CALL(String_Tidy, &store->name, 1);
    save = (GameFile *)store->save.file;
    save->vtbl = ADDR(SaveFile_Vtable);
    CALL(GameFile_Close, save);
    CALL(String_Tidy, &store->save.path, 1);
    CALL(GameFile_Destruct, save);
    CALL(Buffer_Destruct, &store->buffer);
    CALL(Vector_DestroyAll, &store->entries);

    self->run_stamp[0] = ADDR(RunStamp_Vtable);
    self->codec = ADDR(Codec_Vtable);
    CALL(Registry_Close, self->registry);
    CALL_THIS(AT_Trunk_BeforeAdd, &self->unknown_f34);

    *(uint32_t *)self->keyboard = ADDR(Keyboard_Vtable);
    CALL(WindowHandlers_RemoveForCurrentThread, (uint32_t)self->keyboard);

    keys = self->keys;
    CALL(Pad_Destruct, keys + 0x7e0);
    CALL(DirectKeyboard_Destruct, keys + 0x5cc);
    CALL(KeyBindings_Destruct, keys);

    stage = &self->stage;
    stage->vtbl = ADDR(Transition_Vtable);
    script = &stage->script;
    script->vtbl = ADDR(SceneStackRef_Vtable);
    CALL(SharedRef_ReleaseSceneStack, script);
    script->vtbl = ADDR(BaseRef_Vtable);
    CALL(Slide_Destruct, (uint8_t *)stage + 0x48);
    CALL(Array_DestructEach, (uint32_t)stage->layers, 0x10, 4, AT_SharedRef_DestructLayer);

    pointer = self->pointer;
    *(uint32_t *)pointer = ADDR(Pointer_Vtable);
    object_list = (uint32_t *)(pointer + 0xf4);
    object_list[0] = ADDR(ObjectList_Vtable);
    key = (uint32_t)object_list;
    CALL(DwordMap_EraseKey, ADDR(ObjectList_Set), &key);
    CALL(Vector_DestroyAll, object_list ? (Vector *)(object_list + 1) : NULL);

    layout = (Layout *)(pointer + 0x68);
    CALL(String_Tidy, &layout->name, 1);
    CALL(ImageList_Destruct, &layout->list);
    CALL(SoftCursor_Destruct, pointer);

    self->mouse.vtbl = ADDR(GameMouse_Vtable);
    CALL(MouseState_Destruct, &self->mouse);

    self->main_window[0] = ADDR(MainWindow_Vtable);
    CALL(WindowHandlers_RemoveForCurrentThread, (uint32_t)self->main_window);

    CALL(Display_Destruct, &self->display);
    return CALL(ThreadObject_Destruct, (uint32_t *)self);
}
