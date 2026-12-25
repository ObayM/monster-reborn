#include "../types/std.h"

/* one stored binding: a flag byte, then a pointer to the (device, key) pair */
typedef struct KeyEntry KeyEntry;
struct KeyEntry {
    uint8_t flag;   /* 0x00 */
    uint8_t pad[3]; /* 0x01 */
    void *value;    /* 0x04 */
};

/* hands a pair to one action's list; frees it again if the insert did not take ownership */
GAME_FN(0x566500, THISCALL, void, KeyBindings_Append, (void *self, int pair)) {
    Vector *list = (Vector *)self;
    KeyEntry entry;
    entry.flag = (pair != 0);
    entry.value = (void *)pair;
    CALL(Vector_InsertOwned, list, list->last, 1, &entry);
    if (entry.flag != 0) {
        CALL(Mem_Free, entry.value);
    }
}
