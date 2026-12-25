/* The trial version's panel */
#include "../types/asset_list.h"
#include "../types/bust_up.h"
#include "../types/game.h"

/* the duel transition screen; only the fields this touches are known */
typedef struct DuelTransition {
    uint32_t vtbl;          /* 0x00 */
    uint8_t unknown_04;     /* 0x04 */
    uint8_t unknown_05;     /* 0x05 */
    uint8_t unknown_06[2];
    uint32_t unknown_08;    /* 0x08 */
    uint32_t unknown_0c;    /* 0x0c */
    uint32_t unknown_10;    /* 0x10 */
} DuelTransition;

/* constructs the trial panel, loads its pictures and arms the duel transition */
GAME_FN(0x417a50, THISCALL, uint32_t, TrialPanel_Construct, (void *self_))
{
    TrialPanel *panel = (TrialPanel *)self_;
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t path[4];
    uint32_t *vtable;
    int32_t count;
    int32_t index;

    FIELD(uint32_t, frame, 0x14) = (uint32_t)(uintptr_t)panel;
    CALL(ScreenObject_Construct, panel, 2);

    Layout *layout = &panel->pictures;
    panel->time = 0;
    FIELD(uint32_t, frame, 0x18) = (uint32_t)(uintptr_t)layout;

    CALL(AssetList_Construct, layout);
    layout->list.vtbl = ADDR(ImageList_BaseVtable);

    CALL(Vector_Construct, &layout->list.images);
    layout->list.vtbl = ADDR(ImageList_Vtable);
    layout->list.has_load_options = 0;
    layout->list.load_option_c = 0;
    layout->list.load_option_b = 0;
    layout->list.load_option_a = 0;

    layout->name.alloc = FIELD(uint8_t, frame, 0x12);
    CALL(String_Tidy, &layout->name, 0);
    layout->list.vtbl = ADDR(Layout_Vtable);

    panel->vtbl = ADDR(TrialPanel_Vtable);

    String *title = (String *)CALL(String_Construct, frame + 0x2c, STR(0x5eb860, "title/trial.txt"), frame + 0x12);
    String *folder = (String *)CALL(String_Construct, frame + 0x1c, STR(0x5eb5e0, "Mege/y/"), frame + 0x13);

    FIELD(uint32_t, frame, 0x18) = (uint32_t)(uintptr_t)path;
    CALL(String_Concat, path, folder, title);

    /* the load slot takes the file name by value, as four words */
    vtable = (uint32_t *)(uintptr_t)layout->list.vtbl;
    CALL_THIS(vtable[ASSETLIST_LOAD_FROM_FILE / 4], layout, path[0], path[1], path[2], path[3]);

    CALL(String_Tidy, frame + 0x1c, 1);
    CALL(String_Tidy, frame + 0x2c, 1);

    vtable = (uint32_t *)(uintptr_t)layout->list.vtbl;
    count = (int32_t)CALL_THIS(vtable[0x24 / 4], layout);   /* entry count */
    if (count > 0) {
        index = 0;
        do {
            vtable = (uint32_t *)(uintptr_t)layout->list.vtbl;
            CALL_THIS(vtable[ASSETLIST_USE / 4], layout, index, 0xffffffff);

            vtable = (uint32_t *)(uintptr_t)layout->list.vtbl;
            count = (int32_t)CALL_THIS(vtable[0x24 / 4], layout);
            index = index + 1;
        } while (index < count);
    }

    DuelTransition *transition = (DuelTransition *)(uintptr_t)DuelTransition_Instance;
    if (transition != NULL && transition->unknown_04 == 0) {
        transition = (DuelTransition *)(uintptr_t)DuelTransition_Instance;
        transition->unknown_05 = 1;
        transition = (DuelTransition *)(uintptr_t)DuelTransition_Instance;
        transition->unknown_08 = 3;
        transition = (DuelTransition *)(uintptr_t)DuelTransition_Instance;
        transition->unknown_10 = 0x20;
    }

    return (uint32_t)(uintptr_t)panel;
}

GAME_DELETE(0x417bb0, TrialPanel_Delete, TrialPanel_Destruct)

/* Frees the trial panel's pictures, their file name and the base objects. */
GAME_FN(0x417bd0, THISCALL, uint32_t, TrialPanel_Destruct, (TrialPanel *self)) {
    String *name = &self->pictures.name;
    Vector *images = &self->pictures.list.images;

    char *text = name->text;
    if (text != NULL) {
        uint8_t *users = (uint8_t *)text - 1;
        uint8_t count = *users;
        if (count == 0 || count == 0xff) {
            CALL(Mem_Free, users);
        } else {
            *users = count - 1;
        }
    }
    name->text = NULL;
    name->length = 0;
    name->room = 0;
    self->pictures.list.vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), &self->pictures.list, 0x7fffffff);

    uint8_t *first = images->first;
    uint8_t *last = images->last;
    for (uint8_t *it = first; it != last; it += 8)
        CALL(OwnedPtr_Delete, it, 0);
    images->last = first;
    CALL(Mem_Free, images->first);
    images->first = NULL;
    images->last = NULL;
    images->end = NULL;
    CALL(AssetList_Destruct, &self->pictures.list);
    return CALL(ScreenObject_Destruct, self);
}

/* Draws the panel's picture onto the third layer of the stage while the time is 0, then moves the time on. */
GAME_FN(0x417cf0, THISCALL, uint32_t, TrialPanel_Update, (TrialPanel *self)) {
    Game *game = Game_Instance;
    Stage *stage = &game->stage;
    if (stage->layers[2].obj == NULL) {
        uint32_t surface = CALL(Surface_MakeNew);
        uint8_t *layer = (uint8_t *)&stage->layers[2];
        VCALL(layer, 4);
        if (surface != 0) {
            FIELD(uint32_t, layer, 4) = surface;
            FIELD(uint8_t *, layer, 0xc) = layer;
            FIELD(uint8_t *, layer, 8) = layer;
        }
        VCALL(stage->layers[2].obj, SURFACE_CREATE_CLEARED, 800, 600, 0);
        ((Surface *)stage->layers[2].obj)->keep_pixels = 1;
    }

    uint32_t time = self->time;
    void *backdrop = stage->layers[2].obj;
    if (time == 0) {
        void *loader = self->pictures.list.ref.obj;
        uint32_t *index = (uint32_t *)(guest_frame() + 0xc);
        *index = 0;
        VCALL(loader, 0, index);
        VCALL(&self->pictures, ASSETLIST_USE, *index, 0xffffffff);
        FIELD(uint32_t *, self, 0x3c)[*index] = 0;
        void *shown = ((OwnedPtr *)self->pictures.list.images.first)[*index].ptr;
        VCALL(backdrop, SURFACE_DRAW, shown, 0, 0, 0, 0, 0);
    }

    time = self->time + 4;
    self->time = time;
    return time;
}

/* draws the trial panel's bust up onto the game's shared 800x600 surface, creating it first, and ends the panel once its time is up */
GAME_FN(0x417db0, THISCALL, void, TrialPanel_Draw, (TrialPanel *self, void *arg)) {
    Game *game = Game_Instance;

    /* the surface lives in the stage's third layer, made the first time it is asked for */
    if (game->stage.layers[2].obj == NULL) {
        uint32_t surface = CALL(Surface_MakeNew);
        SharedRef *ref = &game->stage.layers[2];
        CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, ref, 0), 4), ref);
        if (surface != 0) {
            ref->obj = (void *)(uintptr_t)surface;
            ref->prev = ref;
            ref->next = ref;
        }
        VCALL((Surface *)game->stage.layers[2].obj, SURFACE_CREATE_CLEARED, 800, 600, 0);
        ((Surface *)game->stage.layers[2].obj)->keep_pixels = 1;
    }

    Surface *surface = game->stage.layers[2].obj;
    VCALL(arg, BUSTUP_DRAW, surface, 0, 0, 0, 0, 0);

    if (self->time >= 0x300) {
        self->active = 0;
        uint32_t transition = DuelTransition_Instance;
        if (transition != 0) {
            FIELD(uint8_t, (void *)(uintptr_t)transition, 5) = 0;
        }
    }
}
