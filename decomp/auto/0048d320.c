#include "../pixels.h"
#include "../types/tutorial.h"

/* constructor: builds the subobjects, then loads tutorial/back.txt under Mege/y/ */
GAME_FN(0x48d320, THISCALL, uint32_t, Tutorial_Construct, (Tutorial *self)) {
    uint32_t backBuf[4];
    uint32_t dirBuf[4];
    uint32_t pathBuf[4];
    uint8_t *backArg = (uint8_t *)backBuf;
    uint8_t *dirArg = (uint8_t *)dirBuf;
    uint8_t emptyAlloc1 = ORIG_STACK(uint8_t, 0x12);
    uint8_t emptyAlloc2 = ORIG_STACK(uint8_t, 0x13);
    Layout *back;
    uint32_t madeBack, madeDir;

    CALL(ScreenObject_Construct, self, 0xb);

    back = &self->back;
    CALL(ImageList_ConstructBase, &back->list);
    CALL(Vector_Construct, &back->list.images);

    back->list.vtbl = ADDR(ImageList_Vtable);
    back->list.has_load_options = 0;
    back->list.load_option_c = 0;
    back->list.load_option_b = 0;
    back->list.load_option_a = 0;
    back->name.alloc = emptyAlloc1;
    CALL(String_Tidy, &back->name, 0);
    back->list.vtbl = ADDR(Layout_Vtable);

    CALL(TutorialBustUp_Construct, &self->bust_up, 0);
    CALL(Balloon_Construct, &self->balloon);
    CALL(Spotlight_Construct, &self->spotlight);

    self->object.vtbl = ADDR(Tutorial_Vtable);
    self->lock = 0;

    uint32_t event = CALL(Replay_GetEvent);
    if (*(uint16_t *)event == 0x100) {
        uint32_t lockEvent = CALL(Replay_GetEvent);
        uint32_t lockValue = *(uint16_t *)(lockEvent + 2);
        CALL(Tutorial_SetLock, self, lockValue);
    }

    self->unknown_18 = 0;
    self->allowed_places = 0;

    madeBack = CALL(String_Construct, backArg, STR(0x5ec84c, "tutorial/back.txt"), (uint32_t)&emptyAlloc1);
    madeDir = CALL(String_Construct, dirArg, STR(0x5eb5e0, "Mege/y/"), (uint32_t)&emptyAlloc2);

    CALL(String_Concat, (uint32_t)pathBuf, madeDir, madeBack);

    {
        uint32_t vtable = back->list.vtbl;
        uint32_t load = *(uint32_t *)vtable;
        CALL_THIS(load, back, pathBuf[0], pathBuf[1], pathBuf[2], pathBuf[3]);
    }

    CALL(String_Tidy, dirArg, 1);
    CALL(String_Tidy, backArg, 1);

    self->object.layer = 0xffffff00;
    FIELD(uint32_t, &self->balloon, 0x08) = 4;
    self->bust_up.object.groups = 4;

    return (uint32_t)self;
}
