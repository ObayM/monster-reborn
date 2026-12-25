#include "../decomp.h"

/* builds the break effect over a card, loads its picture set and plays the sound */
GAME_FN(0x450c30, THISCALL, uint32_t, BreakEffect_Construct, (uint32_t effect, uint32_t card, uint32_t spot_ptr))
{
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t list, art, layer, spot_word, path, prefix, text, card_art, vtbl, fn;
    uint64_t pos;
    uint32_t joined[4];

    CALL(ScreenObject_Construct, effect, 1);
    list = effect + 0x20;
    *(uint32_t *)(effect + 0x10) = 0;
    CALL(AssetList_Construct, list);
    *(uint32_t *)(list) = ADDR(ImageList_BaseVtable);
    CALL(Vector_Construct, list + 0x5c);
    *(uint32_t *)(list) = ADDR(ImageList_Vtable);
    *(uint8_t *)(list + 0x6c) = 0;
    *(uint32_t *)(list + 0x78) = 0;
    *(uint32_t *)(list + 0x74) = 0;
    *(uint32_t *)(list + 0x70) = 0;
    *(uint8_t *)(list + 0x7c) = (uint8_t)spot_ptr;
    CALL(String_Tidy, list + 0x7c, 0);
    *(uint32_t *)(list) = ADDR(Layout_Vtable);

    art = effect + 0xac;
    CALL(CardArt_ConstructBase, art);
    *(uint32_t *)(art + 0x4) = 0xffffffff;
    *(uint32_t *)(art + 0xc) = 0;
    *(uint32_t *)(art + 0x8) = ADDR(CardPictureRef_Vtable);
    *(uint32_t *)(art + 0x14) = 0;
    *(uint32_t *)(art + 0x10) = 0;
    CALL(SharedRef_InitCardPicture, art + 0x18, 0, 0);
    CALL(SharedRef_InitCardPicture, art + 0x28, 0, 0);
    CALL(SharedRef_InitCardPicture, art + 0x38, 0, 0);
    CALL(SharedRef_InitCardPicture, art + 0x48, 0, 0);

    *(uint32_t *)(effect) = ADDR(BreakEffect_Vtable);

    spot_word = *(uint16_t *)spot_ptr;
    if ((spot_word & 0x3e) == 0x16)
        layer = ((spot_word >> 6) & 0xff) * 0x10 + 0x201;
    else
        layer = 0x110;
    *(uint32_t *)(effect + 0xc) = layer;

    spot_word = *(uint16_t *)spot_ptr;
    pos = CALL64(Place_GetScreenPos, spot_word & 1, (spot_word >> 1) & 0x1f, (spot_word >> 6) & 0xff);
    *(uint32_t *)(effect + 0x14) = (uint32_t)pos;
    *(uint32_t *)(effect + 0x18) = (uint32_t)(pos >> 32);

    spot_word = *(uint16_t *)spot_ptr;
    *(uint16_t *)(effect + 0x1c) = (uint16_t)spot_word;
    path = CALL(String_Construct, frame + 0x30, STR(0x5ebd30, "duel/effect/break.txt"), frame + 0x54);
    *(uint32_t *)(frame + 0x14) = path;
    prefix = CALL(String_Construct, frame + 0x20, STR(0x5eb5e0, "Mege/y/"), frame + 0x13);

    CALL(String_Concat, joined, prefix, path);
    vtbl = *(uint32_t *)(list);
    fn = *(uint32_t *)vtbl;
    CALL_THIS(fn, list, joined[0], joined[1], joined[2], joined[3]);

    CALL(String_Tidy, frame + 0x20, 1);

    text = *(uint32_t *)(frame + 0x34);
    if (text != 0) {
        uint8_t users = *(uint8_t *)(text - 1);
        if (users == 0 || users == 0xff)
            CALL(Mem_Free, text - 1);
        else
            *(uint8_t *)(text - 1) = (uint8_t)(users - 1);
    }

    spot_word = *(uint16_t *)spot_ptr;
    card_art = ((spot_word & 0x8000) != 0) ? card : 0;
    CALL(CardArt_SetCard, effect + 0xac, card_art);
    CALL(Sound_Play, 0x10000008, 0);
    return effect;
}
