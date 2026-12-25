#include "../decomp.h"

typedef struct Obj4a4d60 {
    uint32_t f00;   /* 0x00 */
    uint32_t bits;  /* 0x04 */
    uint32_t width; /* 0x08 */
    uint32_t f0c;   /* 0x0c */
    uint32_t f10;   /* 0x10 */
    uint32_t f14;   /* 0x14 */
    uint32_t dc;    /* 0x18 */
} Obj4a4d60;
_Static_assert(offsetof(Obj4a4d60, bits) == 4 &&
               offsetof(Obj4a4d60, width) == 8 &&
               offsetof(Obj4a4d60, dc) == 0x18, "Obj4a4d60");

/* loads a picture into this Dib through the decoder factory and returns a status code.
 * The file name comes in as a String passed by value and is destroyed here. */
GAME_FN(0x4a4d60, THISCALL, uint32_t, Dib_Load,
        (Obj4a4d60 *self, uint32_t name_alloc, uint32_t name_text, uint32_t name_length, uint32_t name_room,
         uint32_t bit_count)) {
    /* name_alloc..name_room are the String's four fields */
    uint32_t stream[12];
    uint32_t width, height;

    CALL(GameFile_Construct, stream);
    CALL(GameFile_LoadInSearchPaths, stream, STACK_ARGS(uint32_t, 0));

    uint32_t factory = Surface_DecoderFactory;
    uint32_t decoder = CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, factory, 0), 0), factory);
    int owned = decoder != 0;
    uint32_t code = 0;

    if (CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, decoder, 0), 0), decoder, stream) != 0) {
        code = 1;
    } else if (CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, decoder, 0), 4), decoder, &width, &height) != 0) {
        code = 2;
    } else if (CALL(Dib_Create, self, width, height, bit_count) != 0) {
        code = 3;
    }
    if (code == 0 &&
        !(bit_count == 0x20 &&
          CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, decoder, 0), 0xc), decoder, self->bits, self->width << 2) == 0)) {
        uint32_t result = CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, decoder, 0), 8), decoder, self->dc);
        if (owned) {
            CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, decoder, 0), 0x18), decoder, 1);
        }
        CALL(GameFile_Destruct, stream);
        if (name_text != 0) {
            uint8_t *refcount = (uint8_t *)(name_text - 1);
            uint8_t users = *refcount;
            if (users == 0 || users == 0xff) {
                CALL(Mem_Free, name_text - 1);
            } else {
                *refcount = (uint8_t)(users - 1);
            }
        }
        return result != 0 ? 4 : 0;
    }

    if (owned) {
        CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, decoder, 0), 0x18), decoder, 1);
    }
    CALL(GameFile_Destruct, stream);
    CALL(String_Tidy, STACK_ARGS(uint32_t, 0), 1);
    return code;
}
