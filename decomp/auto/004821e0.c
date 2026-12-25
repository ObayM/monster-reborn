#include "../types/registry.h"

/* looks up an entry by length-prefixed string key in the registry's list, releasing the refcounted key string on exit */
GAME_FN(0x4821e0, THISCALL, uint32_t, Registry_FindKey,
        (Registry *self, uint32_t unused_a, uint8_t *key, uint32_t key_len, uint32_t unused_b)) {
    SharedRef *it = (SharedRef *)self->keys.first;
    SharedRef *end = (SharedRef *)self->keys.last;
    uint32_t result = 0;

    while (it != end) {
        RegKey *entry = (RegKey *)it->obj;
        const uint8_t *s = key ? key : (const uint8_t *)ADDR(String_Empty);
        uint32_t len = entry->name.length;
        const uint8_t *data = (const uint8_t *)entry->name.text;
        uint32_t n = key_len;
        int32_t cmp = 0;
        if (len < n) n = len;
        while (n != 0) {
            uint8_t a = *data, b = *s;
            if (a != b) {
                cmp = (a < b) ? -1 : 1;
                break;
            }
            data++; s++; n--;
        }
        if (cmp == 0 && len >= key_len && len == key_len) {
            result = entry->hkey;
            break;
        }
        it++;
    }

    Text_Release(key);
    return result;
}
