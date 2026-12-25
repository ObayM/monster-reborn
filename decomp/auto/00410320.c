#include "../decomp.h"

/* destructor: tears down embedded shared-ref (at 0x70), its owned object, and a 4-element array at 0x04 */
GAME_FN(0x410320, THISCALL, uint32_t, Stage_Destruct, (uint8_t *self)) {
    uint8_t *esi;
    uint8_t *edi;
    uint8_t *next;
    uint8_t *prev;

    FIELD(uint32_t, self, 0x00) = ADDR(Transition_Vtable);

    esi = self + 0x70;
    FIELD(uint32_t, esi, 0x00) = ADDR(SceneStackRef_Vtable);
    next = (uint8_t *)FIELD(uint32_t, esi, 0x08);
    if (next != 0) {
        if (next == esi) {
            edi = (uint8_t *)FIELD(uint32_t, esi, 0x04);
            if (edi != 0) {
                while (CALL(SceneStack_GetSceneId, edi + 0x30) != 0) {
                    CALL(Deque_PopFront, edi + 0x30);
                }
                FIELD(uint32_t, edi, 0x1c) = ADDR(SceneRef_Vtable);
                CALL(SharedRef_ReleaseScene, edi + 0x1c);
                FIELD(uint32_t, edi, 0x1c) = ADDR(BaseRef_Vtable);
                FIELD(uint32_t, edi, 0x04) = ADDR(SceneFactoryRef_Vtable);
                CALL(SurfaceFactoryRef_Release, edi + 0x04);
                FIELD(uint32_t, edi, 0x04) = ADDR(BaseRef_Vtable);
                CALL(Mem_Free, edi);
            }
        } else {
            prev = (uint8_t *)FIELD(uint32_t, esi, 0x0c);
            FIELD(uint32_t, next, 0x0c) = (uint32_t)prev;
            FIELD(uint32_t, prev, 0x08) = (uint32_t)next;
        }
        FIELD(uint32_t, esi, 0x0c) = 0;
        FIELD(uint32_t, esi, 0x08) = 0;
    }
    FIELD(uint32_t, esi, 0x04) = 0;

    FIELD(uint32_t, esi, 0x00) = ADDR(BaseRef_Vtable);
    CALL(Slide_Destruct, self + 0x48);
    return CALL(Array_DestructEach, (uint32_t)(self + 0x04), 0x10, 4, AT_SharedRef_DestructLayer);
}
