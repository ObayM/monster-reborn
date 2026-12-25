#include "../decomp.h"

/* Returns nonzero if the header didn't match. */
GAME_FN(0x45ccf0, THISCALL, uint32_t, CryptHeader_Strip, (uint8_t *self, uint32_t *key_ptr, uint32_t *byte_count)) {
    uint32_t differs = CALL(CryptHeader_Differs, self, *key_ptr);
    *byte_count -= 8;
    *key_ptr += 8;
    return differs;
}
