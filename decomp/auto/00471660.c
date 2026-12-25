#include "../types/list_screen.h"

static void Release(String *s) {
    uint8_t *text = (uint8_t *)s->text;
    if (text != 0) {
        uint8_t users = text[-1];
        if (users != 0 && users != 0xff) text[-1] = (uint8_t)(users - 1);
        else CALL(Mem_Free, text - 1);
    }
}

/* 1 if a file in the list has the typed name, 2 if nothing is typed */
GAME_FN(0x471660, THISCALL, uint32_t, ListScreen_FindName, (ListScreen *self)) {
    String entry;                                   /* the base name of one file at a time */
    entry.alloc = ORIG_STACK(uint8_t, 0xf);
    CALL(String_Tidy, &entry, 0);

    if (self->name.text.length == 0) {
        CALL(String_Tidy, &entry, 1);
        return 2;
    }

    for (int32_t row = 0;; row++) {
        int32_t count = self->names.first ? (int32_t)(self->names.last - self->names.first) >> 4 : 0;
        if (row >= count) {
            Release(&entry);
            return 0;
        }

        void *name = ((SharedRef *)self->names.first)[row].obj;
        CALL(String_AssignSub, &entry, name, 0, String_NoPosition);
        CALL_THIS(AT_ListScreen_CutToBaseName, self, &entry);

        uint32_t typed = (uint32_t)self->name.text.text;
        if (typed == 0) typed = ADDR(String_Empty);
        uint32_t found = (uint32_t)entry.text;
        if (found == 0) found = ADDR(String_Empty);

        if (CALL(Crt_StrCompareNoCase, found, typed) == 0) {
            Release(&entry);
            return 1;
        }
    }
}
