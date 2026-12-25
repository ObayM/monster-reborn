#include "../types/std.h"

/* unhooks a shared ref from its ring, deleting the object when this ref is alone on it, and resets it to the base vtable */
static void SharedRef_Drop(SharedRef *ref, uint32_t vtable) {
    ref->vtbl = vtable;
    if (ref->next) {
        if (ref->next == ref) {
            void *obj = ref->obj;
            if (obj) {
                CALL_THIS(*(uint32_t *)*(uint32_t *)obj, obj, 1);
            }
        } else {
            ref->next->prev = ref->prev;
            ref->prev->next = ref->next;
        }
        ref->prev = NULL;
        ref->next = NULL;
    }
    ref->obj = NULL;
    ref->vtbl = ADDR(BaseRef_Vtable);
}

/* destructor: drops the shared refs, tears down the pictures and screen object, clears the screen list */
GAME_FN(0x485020, THISCALL, void, ResultScreen_Destruct, (uint32_t *self)) {
    SharedRef_Drop((SharedRef *)(self + 0x3c), ADDR(FileWindowRef_Vtable));    /* the file window ref at 0xf0 */
    SharedRef_Drop((SharedRef *)(self + 0x38), ADDR(MessageBoxRef_Vtable));    /* the message box ref at 0xe0 */
    SharedRef_Drop((SharedRef *)(self + 0x34), ADDR(QuestionWindowRef_Vtable));                      /* the third ref at 0xd0 */

    uint32_t *screen = self + 0xb;      /* the screen object at 0x2c */
    uint32_t *pictures = screen + 6;    /* the pictures list at 0x44 */
    CALL(String_Tidy, (uint32_t)(pictures + 0x1f), 1);    /* its file name string */
    pictures[0] = ADDR(ImageList_Vtable);
    CALL(ImageList_FreeAll, (uint32_t)pictures);
    CALL(OwnVec_Clear, (uint32_t)(pictures + 0x17));
    CALL(AssetList_Destruct, (uint32_t)pictures);
    CALL(ScreenObject_Destruct, (uint32_t)screen);

    uint32_t *list = self + 6;          /* the screen list object at 0x18 */
    list[0] = ADDR(ObjectList_Vtable);
    uint32_t *key = list;
    CALL(DwordMap_EraseKey, ADDR(ObjectList_Set), (uint32_t)&key);
    uint32_t *first = list ? list + 1 : 0;
    CALL_THIS(AT_Vector_DestroyRefs, (uint32_t)first, first[1], first[2]);
    CALL(Mem_Free, first[1]);
    first[1] = 0;
    first[2] = 0;
    first[3] = 0;
    self[0] = ADDR(Screen_BaseVtable);
}
