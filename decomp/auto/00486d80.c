#include "../types/card_view.h"
#include "../pictures.h"
#include "../types/place_marks.h"

static inline void Layout_Construct(Layout *layout, uint8_t *alloc) {
    CALL(ImageList_ConstructBase, layout);
    CALL(Vector_Construct, &layout->list.images);
    layout->list.vtbl = ADDR(ImageList_Vtable);
    layout->list.has_load_options = 0;
    layout->list.load_option_c = 0;
    layout->list.load_option_b = 0;
    layout->list.load_option_a = 0;
    CALL(Vector_ConstructWithAlloc, &layout->name, alloc);
    layout->list.vtbl = ADDR(Layout_Vtable);
}

/* loads from a file, the name is passed by value */
static inline void Layout_Load(Layout *layout, const uint32_t *name) {
    VCALL(layout, 0, name[0], name[1], name[2], name[3]);
}

GAME_FN(0x486d80, THISCALL, uint32_t, TributeMark_Construct, (TributeMark *self, CardSpot *spot, uint32_t released)) {
    CALL(ScreenObject_Construct, self, 1);
    self->object.vtbl = ADDR(PlaceMark_BaseVtable);
    self->released = released;
    self->time = 0;
    self->angle = 0;
    Layout_Construct(&self->pictures, (uint8_t *)&released);
    self->object.vtbl = ADDR(TributeMark_Vtable);
    self->object.layer = 0x110;

    uint64_t position = CALL64(Place_GetScreenPos, spot->player, spot->place, spot->index);
    self->x = (uint32_t)position;
    self->y = (uint32_t)(position >> 32);
    self->spot = spot->word;

    String file, prefix;
    uint32_t path[4];
    uint32_t file_string = CALL(String_Construct, &file, STR(0x5ec7a0, "duel/effect/sacrifice.txt"), (uint8_t *)&spot);
    /* the empty allocator, whatever is on the original's stack */
    uint8_t alloc[4];
    alloc[0] = ORIG_STACK(uint8_t, 0x13);
    alloc[1] = ORIG_STACK(uint8_t, 0x14);
    alloc[2] = ORIG_STACK(uint8_t, 0x15);
    alloc[3] = ORIG_STACK(uint8_t, 0x16);
    uint32_t prefix_string = CALL(String_Construct, &prefix, STR(0x5eb5e0, "Mege/y/"), alloc);
    CALL(String_Concat, path, prefix_string, file_string);
    Layout_Load(&self->pictures, path);
    CALL(String_Tidy, &prefix, 1);
    CALL(String_Tidy, &file, 1);

    /* eight points at even angles round the card, each at its own random radius */
    int32_t *point = self->ring[0];
    for (int32_t angle = 0; angle < 0x1000; angle += 0x200, point += 2) {
        uint32_t radius = (CALL(Random_Next, (uint32_t *)ADDR(Rand_Twister)) & 0x1f) + 0x10;
        int32_t turn = angle / 8;
        point[0] = ((int32_t)(EASE(turn) * radius) >> 16) + self->x;
        point[1] = ((int32_t)(EASE(turn - 0x80) * radius) >> 16) + self->y;
    }
    return (uint32_t)self;
}
