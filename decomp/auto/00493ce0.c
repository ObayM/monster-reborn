#include "../decomp.h"

typedef struct Obj_493ce0 {
    uint32_t vtbl;        /* 0x00 */
    uint32_t text_04;     /* 0x04  a counted string's text, the byte in front counts its users */
    uint32_t length_08;   /* 0x08 */
    uint32_t room_0c;     /* 0x0c */
    uint32_t unknown_10;  /* 0x10 */
    uint32_t text_14;     /* 0x14  a counted string's text, the byte in front counts its users */
    uint32_t length_18;   /* 0x18 */
    uint32_t room_1c;     /* 0x1c */
} Obj_493ce0;

_Static_assert(offsetof(Obj_493ce0, text_04) == 0x04 &&
               offsetof(Obj_493ce0, length_08) == 0x08 &&
               offsetof(Obj_493ce0, room_0c) == 0x0c &&
               offsetof(Obj_493ce0, text_14) == 0x14 &&
               offsetof(Obj_493ce0, length_18) == 0x18 &&
               offsetof(Obj_493ce0, room_1c) == 0x1c, "Obj_493ce0");

/* releases two reference-counted blocks and clears their pointers/fields */
GAME_FN(0x493ce0, THISCALL, void, WinApp_FreeSettings, (Obj_493ce0 *self)) {
    uint32_t text;
    uint8_t users;

    text = self->text_14;
    if (text != 0) {
        users = *(uint8_t *)(text - 1);
        if (users == 0 || users == 0xff) {
            CALL(Mem_Free, text - 1);
        } else {
            *(uint8_t *)(text - 1) = (uint8_t)(users - 1);
        }
    }
    self->text_14 = 0;
    self->length_18 = 0;
    self->room_1c = 0;

    text = self->text_04;
    if (text != 0) {
        users = *(uint8_t *)(text - 1);
        if (users != 0 && users != 0xff) {
            *(uint8_t *)(text - 1) = (uint8_t)(users - 1);
            self->text_04 = 0;
            self->length_08 = 0;
            self->room_0c = 0;
            return;
        }
        CALL(Mem_Free, text - 1);
    }
    self->text_04 = 0;
    self->length_08 = 0;
    self->room_0c = 0;
}
