#include "../decomp.h"

/* sets a list of 8-byte entries (terminated by null/empty-string first field) and initializes per-entry arrays */
GAME_FN(0x549840, THISCALL, uint32_t, AssetList_SetEntries, (uint32_t *self, uint32_t *list)) {
    int32_t count;
    int32_t i;
    char *s;

    if (FIELD(uint8_t, self, 0x48) == 0 && self[1] != 0) {
        return 0;
    }
    self[2] = (uint32_t)list;
    count = 0;
    s = (char *)list[0];
    while (s != NULL && *s != 0) {
        list += 2;
        count++;
        s = (char *)list[0];
    }
    CALL_THIS(FIELD(uint32_t, (void *)self[0], 0x38), self, count);
    i = 0;
    if (count > 0) {
        do {
            uint32_t *src = (uint32_t *)self[2];
            uint32_t *a = (uint32_t *)self[7];
            uint32_t v = src[1];
            i++;
            a[i - 1] = v;
            ((uint32_t *)self[10])[i - 1] = 0;
        } while (i < count);
    }
    return 0;
}
