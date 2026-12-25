#include "../types/label.h"

/* the picture registry behind Label_Pictures: a lookup object that turns an index into a slot,
 * a state flag per slot and one surface per slot */
typedef struct PictureRegistry {
    uint32_t vtbl;              /* 0x00 */
    uint8_t unknown_04[0x24];   /* 0x04 */
    uint32_t *states;           /* 0x28 */
    uint8_t unknown_2c[0x24];   /* 0x2c */
    void *lookup;               /* 0x50 */
    uint8_t unknown_54[0x0c];   /* 0x54 */
    struct PictureEntry { uint32_t unknown_00; Surface *surface; } *entries; /* 0x60 */
} PictureRegistry;

/* looks up the entry for an index, clears it, and stores the result in the label */
GAME_FN(0x46ff50, THISCALL, uint32_t, Label_SetPicture, (Label *self, int32_t idx, int32_t flag)) {
    PictureRegistry *registry = (PictureRegistry *)Label_Pictures;
    int32_t slot = idx;
    int32_t width, height;

    VCALL(registry->lookup, 0x00, &slot);
    VCALL(registry, 0x08, slot, 0xffffffff);
    registry->states[slot] = 0;

    VCALL(registry->entries[slot].surface, SURFACE_GET_SIZE, &width, &height);

    if (flag != 0) {
        self->cell_width = flag;
        self->cell_height = height;
        self->picture = idx;
        return (uint32_t)height;
    }
    self->picture = idx;
    self->cell_width = width / 11;
    self->cell_height = height;
    return (uint32_t)width * 0x2e8ba2e9;
}
