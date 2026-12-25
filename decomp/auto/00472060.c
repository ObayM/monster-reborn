#include "../types/list_screen.h"

/* copies the file name of the row picked in the list into the name box */
GAME_FN(0x472060, THISCALL, void, ListScreen_TakeChosenName, (ListScreen *screen)) {
    SharedRef chosen;
    int32_t index;

    chosen.vtbl = ADDR(StringRef_Vtable);
    chosen.obj = NULL;
    chosen.next = NULL;
    chosen.prev = NULL;

    index = screen->chosen_row;
    if (index >= 0) {
        uint32_t begin = (uint32_t)screen->names.first;
        int32_t count;
        if (begin == 0) {
            count = 0;
        } else {
            count = (int32_t)((uint32_t)screen->names.last - begin) >> 4;
        }
        if (count > index) {
            SharedRef *elem = (SharedRef *)(begin + ((uint32_t)index << 4));
            if (&chosen != elem) {
                uint32_t text;
                uint32_t name[4];   /* a std::string built on the stack, passed by value */
                CALL_THIS(GAME_VAR(uint32_t, ADDR(StringRef_Vtable) + 0x4), &chosen);
                if (elem->next != NULL) {
                    chosen.next = elem;
                    chosen.prev = elem->prev;
                    elem->prev->next = &chosen;
                    elem->prev = &chosen;
                }
                chosen.obj = elem->obj;
                text = CALL(SharedRef_GetObject, &chosen);
                name[0] = *(uint8_t *)text;
                name[1] = 0;
                name[2] = 0;
                name[3] = 0;
                CALL(String_AssignSub, name, text, 0, String_NoPosition);
                CALL(ListScreen_SetName, screen, name[0], name[1], name[2], name[3]);
            } else {
                uint32_t text;
                uint32_t name[4];
                text = CALL(SharedRef_GetObject, &chosen);
                name[0] = *(uint8_t *)text;
                name[1] = 0;
                name[2] = 0;
                name[3] = 0;
                CALL(String_AssignSub, name, text, 0, String_NoPosition);
                CALL(ListScreen_SetName, screen, name[0], name[1], name[2], name[3]);
            }
        }
    }

    /* let go of the copy again */
    chosen.vtbl = ADDR(StringRef_Vtable);
    if (chosen.next != NULL) {
        if (chosen.next == &chosen) {
            if (chosen.obj != NULL) {
                CALL(String_Tidy, chosen.obj, 1);
                CALL(Mem_Free, chosen.obj);
                return;
            }
        } else {
            chosen.next->prev = chosen.prev;
            chosen.prev->next = chosen.next;
        }
    }
}
