#include "../decomp.h"

/* lets go of the wide string's buffer if asked to, then empties the string. The buffer starts one byte before the text */
typedef struct WideHolder54d170 WideHolder54d170;
struct WideHolder54d170 {
    uint32_t field0;  /* 0x00 */
    void *text;       /* 0x04 */
    uint32_t field8;  /* 0x08 */
    uint32_t fieldc;  /* 0x0c */
};
_Static_assert(offsetof(WideHolder54d170, text) == 4 && offsetof(WideHolder54d170, field8) == 8 &&
               offsetof(WideHolder54d170, fieldc) == 0xc, "WideHolder54d170");

GAME_FN(0x54d170, THISCALL, void, WideString_Tidy, (WideHolder54d170 *self, uint8_t release)) {
    if (release != 0 && self->text != NULL) {
        uint8_t *text = (uint8_t *)self->text;
        uint8_t users = text[-1];
        if (users == 0 || users == 0xff)
            CALL(Mem_Free, text - 2);
        else
            text[-1] = users - 1;
    }
    self->text = NULL;
    self->field8 = 0;
    self->fieldc = 0;
}
