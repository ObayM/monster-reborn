/* Ending screen */
#include "../types/asset_list.h"
#include "../types/game.h"
#include "../types/keys.h"
#include "../pictures.h"
#include "../types/scene_stack.h"
#include "../types/screen.h"

/* initializes the ending screen: loads ending/ending.txt into the panel and resets its state */
GAME_FN(0x458e40, THISCALL, uint32_t, Ending_Init, (uint8_t *self)) {
    uint32_t *count = (uint32_t *)(guest_frame() + 8);
    Game *game = FIELD(Game *, self, 0xc);
    FIELD(uint8_t *, self, 0x9c) = self;
    CALL(KeyBindings_IgnoreUntilUpdate, (GameKeys *)game->keys);
    game = FIELD(Game *, self, 0xc);
    VCALL(&game->mouse, 0x18);

    ImageList *list = (ImageList *)(self + 0x10);
    CALL(ImageList_LoadGameFile, list, STR(0x5ebe44, "ending/ending.txt"));
    void *ref = list->ref.obj;
    uint32_t vtbl = FIELD(uint32_t, ref, 0);
    *count = 1;
    CALL_THIS(FIELD(uint32_t, vtbl, 0), ref, count);
    uint32_t index = *count;

    VCALL(list, ASSETLIST_USE, index, 0xffffffff);
    ((int32_t *)((AssetList *)list)->age.data)[index] = 0;

    Surface *picture = (Surface *)((OwnedPtr *)list->images.first)[index].ptr;
    uint32_t result = VCALL(picture, SURFACE_SET_KEY_BYTES, 0xff, 0xff, 0xff);

    FIELD(uint32_t, self, 0xa0) = 0;
    return result;
}

/* the stack of the original. The argument's slot is reused for the number of a picture */
struct ending_frame {
    uint8_t unused_00[0x10];
    int number;                 /* table line and picture of the line being drawn */
    uint32_t offset;            /* its place in the table, in bytes from the first one */
    int x;                      /* first the scroll of the back picture */
    int scroll;                 /* of the front picture and the lines */
    struct rect back_lower;
    struct rect back_upper;
    struct rect front_lower;
    struct rect front_upper;
    uint8_t unused_60[4];
    union { uint32_t dst; int picture; } slot;
};

static void set_rect(struct rect *r, int left, int top, int right, int bottom)
{
    r->left = left;
    r->top = top;
    r->right = right;
    r->bottom = bottom;
}

static void draw_line(struct ending_frame *frame, ImageList *pictures, uint32_t dst, int y)
{
    uint32_t loader = (uint32_t)pictures->ref.obj;
    frame->slot.picture = frame->number;
    VCALL(loader, 0, &frame->slot.picture);
    VCALL(pictures, ASSETLIST_USE, frame->slot.picture, -1);
    ((int *)((AssetList *)pictures)->age.data)[frame->slot.picture] = 0;
    OwnedPtr *loaded = (OwnedPtr *)pictures->images.first;
    uint32_t table = FIELD(uint32_t, dst, 0);
    void *line = loaded[frame->slot.picture].ptr;
    CALL_THIS(FIELD(uint32_t, table, 0x4c), dst, line, frame->x, y, 0, 0, 0);
}

/* scrolls the two pictures and the lines of the ending, a click goes back to the title */
GAME_FN(0x458ee0, THISCALL, void, Ending_Update, (Screen *self, uint8_t *unused))
{
    struct ending_frame *frame = (struct ending_frame *)guest_frame();
    ImageList *pictures = (ImageList *)((uint8_t *)self + 0x10);
    int time = FIELD(uint32_t, self, 0xa0) + 1;
    FIELD(uint32_t, self, 0xa0) = time;
    frame->back_lower.bottom = 600;
    int back_scroll = time / 2 % 600;
    uint32_t dst = frame->slot.dst;
    uint32_t vtbl = FIELD(uint32_t, dst, 0);
    frame->back_upper.left = 0;
    frame->back_upper.right = 800;
    frame->back_lower.right = 800;
    frame->back_upper.top = 0;
    frame->back_lower.left = 0;
    frame->x = back_scroll;
    frame->back_upper.bottom = back_scroll;
    frame->back_lower.top = back_scroll;
    uint32_t half = CALL(ImageList_Get, pictures, 0);
    CALL_THIS(FIELD(uint32_t, vtbl, SURFACE_DRAW), dst, half, 0, 0, &frame->back_lower, 0, 0);
    vtbl = FIELD(uint32_t, dst, 0);
    half = CALL(ImageList_Get, pictures, 0);
    CALL_THIS(FIELD(uint32_t, vtbl, SURFACE_DRAW), dst, half, 0, 600 - back_scroll, &frame->back_upper, 0, 0);

    frame->front_lower.bottom = 600;
    frame->slot.picture = 1;
    int scroll = (int)(FIELD(uint32_t, self, 0xa0) * 3) / 2 % 600;
    frame->front_upper.right = 800;
    frame->front_lower.right = 800;
    void *loader = pictures->ref.obj;
    frame->front_upper.left = 0;
    frame->front_upper.top = 0;
    frame->front_lower.left = 0;
    uint32_t loader_table = FIELD(uint32_t, loader, 0);
    frame->front_upper.bottom = scroll;
    frame->front_lower.top = scroll;
    frame->scroll = scroll;
    CALL_THIS(FIELD(uint32_t, loader_table, 0), loader, &frame->slot.picture);
    int i = frame->slot.picture;
    VCALL(pictures, ASSETLIST_USE, i, -1);
    i = frame->slot.picture;
    ((int *)((AssetList *)pictures)->age.data)[i] = 0;
    OwnedPtr *loaded = (OwnedPtr *)pictures->images.first;
    uint32_t table = FIELD(uint32_t, dst, 0);
    void *picture = loaded[i].ptr;
    CALL_THIS(FIELD(uint32_t, table, SURFACE_COPY_KEYED), dst, picture, 0, 0, &frame->front_lower, 0, 0);

    frame->slot.picture = 1;
    loader = pictures->ref.obj;
    VCALL(loader, 0, &frame->slot.picture);
    i = frame->slot.picture;
    VCALL(pictures, ASSETLIST_USE, i, -1);
    ((int *)((AssetList *)pictures)->age.data)[i = frame->slot.picture] = 0;
    loaded = (OwnedPtr *)pictures->images.first;
    table = FIELD(uint32_t, dst, 0);
    picture = loaded[i].ptr;
    CALL_THIS(FIELD(uint32_t, table, SURFACE_COPY_KEYED), dst, picture, 0, 600 - scroll, &frame->front_upper, 0, 0);

    frame->number = 2;
    frame->offset = 0;
    do {
        int entry = FIELD(int, FIELD(uint32_t, self, 0x18), frame->offset + 0x14);
        int step = entry / 1000;
        int rest = entry % 1000;
        frame->x = step;
        int y = rest - frame->scroll;
        if (y < 0) {
            draw_line(frame, pictures, dst, y);
            y += 600;
        }
        draw_line(frame, pictures, dst, y);
        uint32_t offset = frame->offset;
        int number = frame->number + 1;
        frame->offset = offset + 8;
        frame->number = number;
    } while (frame->number - 2 < 4);

    Game *game = (Game *)self->game;
    if ((uint8_t)VCALL(&game->mouse, MOUSE_IS_PRESSED1))
        VCALL(self->scenes, SCENESTACK_GO_TO, SCREEN_TITLE);
}
