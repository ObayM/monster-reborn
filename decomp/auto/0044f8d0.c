#include "../types/image_list.h"

static void Name_Free(String *name)
{
    char *text = name->text;
    if (text) {
        uint8_t users = text[-1];
        if (users == 0 || users == 0xff)
            CALL(Mem_Free, text - 1);
        else
            text[-1] = (uint8_t)(users - 1);
    }
    String_Reset(name);
}

static void Layout_Destruct(Layout *layout)
{
    Name_Free(&layout->name);
    layout->list.vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(ImageList_Vtable[5], layout, 0x7fffffff);
    CALL(OwnVec_Erase, &layout->list.images, layout->list.images.first, layout->list.images.last);
    CALL(OwnVec_Clear, &layout->list.images);
    CALL(AssetList_Destruct, layout);
}

/* the last user of the card art takes its two picture lists with it */
static void CardArt_Leave(void)
{
    if (--CardArt_Users != 0)
        return;
    if (CardArt_FullList) {
        VCALL(CardArt_FullList, IMAGELIST_DELETE, 1);
        CardArt_FullList = NULL;
    }
    if (CardArt_MiniList) {
        VCALL(CardArt_MiniList, IMAGELIST_DELETE, 1);
        CardArt_MiniList = NULL;
    }
}

GAME_FN(0x44f8d0, THISCALL, uint32_t, SummonEffect_Destruct, (uint8_t *self)) {
    Layout_Destruct((Layout *)(self + 0x28));
    FIELD(uint32_t, self, 0x24) = ADDR(CardArt_Vtable);
    CardArt_Leave();
    return CALL(ScreenObject_Destruct, self);
}
