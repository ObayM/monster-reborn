#include "../types/bust_up.h"
#include "../pictures.h"

/* constructor: sets up the reaction cut-in, builds "Mege/y/<name>" and has the layout load it */
GAME_FN(0x4166f0, THISCALL, uint32_t, BustUpReaction_Construct,
        (BustUpReaction *self, const char *name, uint32_t sound, uint32_t blocking)) {
    String path, prefix;
    uint32_t joined[4];

    CALL(ScreenObject_Construct, self, (uint32_t)(((uint8_t)blocking != 0) + 1));

    self->sound = sound;
    self->time = 0;
    self->next_sound = 0;
    self->blocking = (uint8_t)blocking;

    Layout *pictures = &self->pictures;
    uint32_t allocator = (uint32_t)pictures;

    CALL(ImageList_ConstructBase, &pictures->list);
    CALL(Vector_Construct, &pictures->list.images);

    pictures->list.vtbl = ADDR(ImageList_Vtable);
    pictures->list.has_load_options = 0;
    pictures->list.load_option_c = 0;
    pictures->list.load_option_b = 0;
    pictures->list.load_option_a = 0;
    pictures->name.alloc = (uint8_t)allocator;
    CALL(String_Tidy, &pictures->name, 0);

    pictures->list.vtbl = ADDR(Layout_Vtable);
    self->picture.obj = NULL;
    self->picture.vtbl = ADDR(BustUpPictureRef_Vtable);
    self->picture.prev = NULL;
    self->picture.next = NULL;
    self->vtbl = ADDR(BustUpReaction_Vtable);

    uint8_t *path_text = (uint8_t *)CALL(String_Construct, &path, name, (uint8_t *)&allocator);
    uint8_t *prefix_text = (uint8_t *)CALL(String_Construct, &prefix, STR(0x5eb5e0, "Mege/y/"), (uint8_t *)&sound);
    CALL(String_Concat, joined, prefix_text, path_text);
    VCALL(pictures, 0, joined[0], joined[1], joined[2], joined[3]);

    CALL(String_Tidy, &prefix, 1);
    CALL(String_Tidy, &path, 1);

    self->layer = 0xf01;
    if (self->blocking != 0) {
        uint8_t *transition = (uint8_t *)DuelTransition_Instance;
        if (transition != NULL && transition[4] == 0) {
            transition[5] = 1;
            transition = (uint8_t *)DuelTransition_Instance;
            *(uint32_t *)(transition + 8) = 3;
            transition = (uint8_t *)DuelTransition_Instance;
            *(uint32_t *)(transition + 0x10) = 0x20;
        }
    }
    return (uint32_t)self;
}
