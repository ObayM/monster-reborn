#include "../decomp.h"

/* destroys the embedded shared references and owned nested object, then tears down the contained array */
GAME_FN(0x410470, THISCALL, uint32_t, Stage_DestructAlt, (uint8_t *self)) {
    uint8_t *edi = self + 0x70;
    uint8_t *next;

    FIELD(uint32_t, self, 0x00) = ADDR(Transition_Vtable);
    FIELD(uint32_t, edi, 0x00) = ADDR(SceneStackRef_Vtable);

    next = (uint8_t *)(uintptr_t)FIELD(uint32_t, edi, 0x08);
    if (next != 0) {
        if (next == edi) {
            uint8_t *obj = (uint8_t *)(uintptr_t)FIELD(uint32_t, edi, 0x04);
            if (obj != 0) {
                while (FIELD(uint32_t, obj, 0x5c) != 0) {
                    CALL(Deque_PopFront, obj + 0x30);
                }

                FIELD(uint32_t, obj, 0x1c) = ADDR(SceneRef_Vtable);
                CALL(SharedRef_ReleaseScene, obj + 0x1c);
                FIELD(uint32_t, obj, 0x1c) = ADDR(BaseRef_Vtable);

                uint8_t *esi = obj + 0x04;
                next = (uint8_t *)(uintptr_t)FIELD(uint32_t, obj, 0x0c);
                FIELD(uint32_t, esi, 0x00) = ADDR(SceneFactoryRef_Vtable);

                if (next != 0) {
                    if (next == esi) {
                        CALL(Mem_Free, FIELD(uint32_t, esi, 0x04));
                    } else {
                        FIELD(uint32_t, next, 0x0c) = FIELD(uint32_t, esi, 0x0c);
                        uint8_t *prev = (uint8_t *)(uintptr_t)FIELD(uint32_t, esi, 0x0c);
                        FIELD(uint32_t, prev, 0x08) = FIELD(uint32_t, esi, 0x08);
                    }
                    FIELD(uint32_t, esi, 0x0c) = 0;
                    FIELD(uint32_t, esi, 0x08) = 0;
                }

                FIELD(uint32_t, esi, 0x04) = 0;
                FIELD(uint32_t, esi, 0x00) = ADDR(BaseRef_Vtable);
                CALL(Mem_Free, obj);
            }

            FIELD(uint32_t, edi, 0x0c) = 0;
            FIELD(uint32_t, edi, 0x08) = 0;
        } else {
            FIELD(uint32_t, next, 0x0c) = FIELD(uint32_t, edi, 0x0c);
            uint8_t *prev = (uint8_t *)(uintptr_t)FIELD(uint32_t, edi, 0x0c);
            FIELD(uint32_t, prev, 0x08) = FIELD(uint32_t, edi, 0x08);
            FIELD(uint32_t, edi, 0x0c) = 0;
            FIELD(uint32_t, edi, 0x08) = 0;
        }
    }

    FIELD(uint32_t, edi, 0x04) = 0;
    FIELD(uint32_t, edi, 0x00) = ADDR(BaseRef_Vtable);

    CALL(Slide_Destruct, self + 0x48);
    return CALL(Array_DestructEach, self + 0x04, 0x10, 4, AT_SharedRef_DestructLayer);
}
