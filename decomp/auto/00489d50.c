#include "../types/asset_list.h"
#include "../pictures.h"
#include "../types/screen.h"

/* the two halves of ImageList_Get written out: has the picture loaded and notes that it was just used */
static inline void Layout_Load(Layout *layout, int32_t *index) {
    void *loader = layout->list.ref.obj;
    VCALL(loader, 0, index);
    VCALL(layout, ASSETLIST_USE, *index, -1);
    ((int32_t *)((AssetList *)layout)->age.data)[*index] = 0;
}

static inline Surface *Layout_Image(Layout *layout, int32_t index) {
    return ((OwnedPtr *)layout->list.images.first)[index].ptr;
}

/* the position that comes with a name in the layout file, as x * 1000 + y */
static inline int32_t Layout_Position(Layout *layout, int32_t index) {
    return ((AssetList *)layout)->entries[index].priority;
}

/* a picture of the options menu at its position, drawn by the target's method at slot */
static inline void DrawOption(TitleScreen *self, Surface *target, int32_t *index, int32_t position, uint32_t slot) {
    Layout_Load(&self->options, index);
    VCALL(target, slot, Layout_Image(&self->options, *index), position / 1000, position % 1000, 0, 0, 0);
}

static inline void DrawOptionPart(TitleScreen *self, Surface *target, int32_t position, uint32_t index) {
    uint32_t vtbl = target->vtbl; /* read before the picture is loaded */
    uint32_t picture = CALL(ImageList_Get, &self->options, index);
    CALL_THIS(FIELD(uint32_t, vtbl, SURFACE_DRAW), target, picture, position / 1000, position % 1000, 0, 0, 0);
}

/* Draws the options menu, faded as a whole unless alpha is 0x100. highlighted 2 and up lights one of the choices */
GAME_FN(0x489d50, THISCALL, void, TitleScreen_DrawOptions,
        (TitleScreen *self, Surface *target, int32_t highlighted, uint32_t alpha)) {
    int32_t mouse[2]; /* asked for and not used */
    VCALL(Mouse_Object, 4, &mouse[1], &mouse[0]);
    int32_t index;

    if (alpha != 0x100) {
        int32_t position = Layout_Position(&self->options, 0);
        index = 0;
        Layout_Load(&self->options, &index);
        VCALL(target, 0x18, Layout_Image(&self->options, index), position / 1000, position % 1000, alpha, 0, 0, 0);
        return;
    }

    DrawOptionPart(self, target, Layout_Position(&self->options, 0), 0);

    int32_t mode = Config_DisplayMode;
    if (mode == 0) {
        DrawOptionPart(self, target, Layout_Position(&self->options, 1), 1);
    } else if (mode == 0x10 || mode == 0x18 || mode == 0x20) {
        DrawOptionPart(self, target, Layout_Position(&self->options, 2), 2);
        int32_t choice = mode / 8;
        int32_t position = Layout_Position(&self->options, choice + 1);
        index = choice + 1;
        DrawOption(self, target, &index, position, SURFACE_DRAW);
    }

    index = (Level_Stage == 0) + 6;
    DrawOption(self, target, &index, Layout_Position(&self->options, index), 0x4c);

    if (Save_UseForbiddenList) {
        index = 8;
        DrawOption(self, target, &index, Layout_Position(&self->options, 8), 0x4c);
    }

    if (highlighted >= 2) {
        int32_t choice = highlighted - 2;
        int32_t position = Layout_Position(&self->options, choice + 1);
        index = choice + 1;
        Layout_Load(&self->options, &index);
        VCALL(target, SURFACE_DRAW_FADED, Layout_Image(&self->options, index), position / 1000, position % 1000, 0x80,
              0, 0, 0);
    }
}
