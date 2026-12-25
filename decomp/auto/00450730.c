#include "../pictures.h"
#include "../types/screen_effect.h"

/* makes an empty card picture list, or NULL if there was no room */
static Layout *make_card_list(void *allocator)
{
    Layout *list = (Layout *)CALL(Mem_Alloc, sizeof(Layout));
    if (list) {
        CALL(ImageList_Construct, list);
        CALL(Vector_ConstructWithAlloc, &list->name, allocator);
        list->list.vtbl = ADDR(Layout_Vtable);
    }
    return list;
}

/* An activation effect with a given card's picture. */
GAME_FN(0x450730, THISCALL, uint32_t, ShowCardEffect_Construct, (uint8_t *self, uint32_t card))
{
    uint8_t *frame = (uint8_t *)guest_frame();
    ShowCardEffect *effect = (ShowCardEffect *)self;
    uint32_t strbuf[4] = {0, 0, 0, 0};

    /* base-constructor descriptor and spilled self */
    FIELD(uint32_t, frame, 0x14) = (uint32_t)(uintptr_t)self;
    FIELD(uint16_t, frame, 0x12) = 0x8016;
    CALL(ActivateEffect_Construct, self, card, frame + 0x12);

    effect->art.vtbl = ADDR(CardArt_Vtable);

    /* the first user of the card pictures has both lists made and loaded */
    if (CardArt_Users++ == 0) {
        CardArt_FullList = make_card_list(frame + 0x2c);
        CardArt_MiniList = make_card_list(frame + 0x0f);

        /* first list: "Mege/card/list_card.txt" */
        CALL(String_Construct, strbuf, STR(0x5eb89c, "Mege/card/list_card.txt"), frame + 0x10);
        VCALL(CardArt_FullList, 0, strbuf[0], strbuf[1], strbuf[2], strbuf[3]);

        /* second list: "Mege/mini/list_card.txt" */
        CALL(String_Construct, strbuf, STR(0x5eb884, "Mege/mini/list_card.txt"), frame + 0x11);
        VCALL(CardArt_MiniList, 0, strbuf[0], strbuf[1], strbuf[2], strbuf[3]);

        /* the first picture of each list hands its size to two globals */
        Surface *picture = (Surface *)CALL(ImageList_Get, CardArt_FullList, 0);
        VCALL(picture, SURFACE_GET_SIZE, ADDR(CardArt_FullWidth), ADDR(CardArt_FullHeight));

        picture = (Surface *)CALL(ImageList_Get, CardArt_MiniList, 0);
        VCALL(picture, SURFACE_GET_SIZE, ADDR(CardArt_MiniWidth), ADDR(CardArt_MiniHeight));
    }

    effect->activate.effect.vtbl = ADDR(ShowCardEffect_Vtable);
    effect->activate.x = GAME_VAR(uint32_t, 0x5db570);
    effect->activate.y = 0x12c;
    effect->activate.effect.layer = 0x110;
    effect->activate.effect.time = -128;
    effect->card = card;

    return (uint32_t)(uintptr_t)self;
}
