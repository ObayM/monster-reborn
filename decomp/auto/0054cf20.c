#include "../decomp.h"

/* a wide string, laid out like String but with a two-byte header: the byte in front counts who
 * else uses it, and the allocation starts one byte earlier still */
typedef struct WideString WideString;
struct WideString {
    uint8_t alloc;          /* 0x00 */
    uint16_t *text;         /* 0x04 */
    uint32_t length;        /* 0x08 */
    uint32_t room;          /* 0x0c */
};
_Static_assert(sizeof(WideString) == 0x10, "WideString");

GAME_FN(0x54cf20, THISCALL, void, WideString_Free, (WideString *self)) {
    uint8_t *buf = (uint8_t *)self->text;
    if (buf != NULL) {
        uint8_t users = buf[-1];
        if (users == 0 || users == 0xff) {
            CALL(Mem_Free, buf - 2);
        } else {
            buf[-1] = (uint8_t)(users - 1);
        }
    }
    self->text = NULL;
    self->length = 0;
    self->room = 0;
}
