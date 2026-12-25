#include "../types/std.h"

/* shared-reference release: last holder tears down a refcounted-element vector and frees it */
GAME_FN(0x45b830, THISCALL, void, SharedRef_ReleaseStringList, (SharedRef *self)) {
    SharedRef *next = self->next;
    if (next == NULL) {
        self->obj = NULL;
        return;
    }
    if (next == self) {
        Vector *vec = self->obj;
        if (vec != NULL) {
            String *s = (String *)vec->first;
            String *end = (String *)vec->last;
            while (s != end) {
                if (s->text != NULL) {
                    uint8_t *users = (uint8_t *)CALL_THIS(AT_String_UsersByte, s, s->text);
                    if (*users == 0) {
                        CALL_THIS(AT_String_FreeBuffer, s, s->text - 1, s->room + 2);
                    } else {
                        users = (uint8_t *)CALL_THIS(AT_String_UsersByte, s, s->text);
                        if (*users == 0xff) {
                            CALL_THIS(AT_String_FreeBuffer, s, s->text - 1, s->room + 2);
                        } else {
                            users = (uint8_t *)CALL_THIS(AT_String_UsersByte, s, s->text);
                            --*users;
                        }
                    }
                }
                String_Reset(s);
                s++;
            }
            CALL(Mem_Free, vec->first);
            vec->first = NULL;
            vec->last = NULL;
            vec->end = NULL;
            CALL(Mem_Free, vec);
            self->prev = NULL;
            self->next = NULL;
            self->obj = NULL;
            return;
        }
    } else {
        self->next->prev = self->prev;
        self->prev->next = self->next;
    }
    self->prev = NULL;
    self->next = NULL;
    self->obj = NULL;
}
