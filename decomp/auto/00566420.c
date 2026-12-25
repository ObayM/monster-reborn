#include "../types/keys.h"

/* one stored binding: a flag byte, then a pointer to the (device, key) pair */
typedef struct KeyEntry KeyEntry;
struct KeyEntry {
    uint8_t flag;   /* 0x00 */
    uint8_t pad[3]; /* 0x01 */
    void *value;    /* 0x04 */
};

/* a (device, key) pair on the heap */
typedef struct KeyPair KeyPair;
struct KeyPair {
    void *device;   /* 0x00 */
    uint32_t key;   /* 0x04 */
};

/* One more key of a device for this action. */
GAME_FN(0x566420, THISCALL, uint32_t, KeyBindings_Add, (GameKeys *self, uint32_t index, uint32_t device, uint32_t key)) {
    KeyPair *pair = (KeyPair *)CALL(Mem_Alloc, sizeof(KeyPair));
    pair->device = (void *)device;
    pair->key = key;
    return CALL_FAST(AT_KeyBindings_Append, &self->unknown_04[0x44 + index * 0x10], key, pair);
}
