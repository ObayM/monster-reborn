#include "../decomp.h"

/* Constructor for the deck object and its embedded subobjects. */
GAME_FN(0x46ee40, THISCALL, uint8_t *, DeckCardInfo_Construct, (uint8_t *self)) {
    uint8_t *edi;
    uint8_t *ebp;
    uint8_t *ebxPtr;
    uint8_t al;

    CALL(CardInfo_Construct, self);

    edi = self + 0x1f0;
    FIELD(uint32_t, self, 0x1e0) = 0;
    FIELD(uint32_t, self, 0x1e4) = 0x80;
    FIELD(uint32_t, self, 0x1e8) = 0;
    FIELD(uint32_t, self, 0x1ec) = 0xffffffff;

    CALL(AssetList_Construct, edi);
    FIELD(uint32_t, edi, 0x00) = ADDR(ImageList_BaseVtable);
    CALL(Vector_Construct, edi + 0x5c);
    FIELD(uint32_t, edi, 0x00) = ADDR(ImageList_Vtable);
    FIELD(uint8_t, edi, 0x6c) = 0;
    FIELD(uint32_t, edi, 0x78) = 0;
    FIELD(uint32_t, edi, 0x74) = 0;
    FIELD(uint32_t, edi, 0x70) = 0;

    al = ORIG_STACK(uint8_t, 0x13);
    FIELD(uint8_t, edi, 0x7c) = al;
    CALL(String_Tidy, edi + 0x7c, 0);
    FIELD(uint32_t, edi, 0x00) = ADDR(Layout_Vtable);

    edi = self + 0x27c;
    CALL(Surface_Construct, edi);

    ebp = self + 0x2fc;
    CALL(DetailBar_Construct, ebp);

    FIELD(uint32_t, self, 0x00) = ADDR(DeckCardInfo_Vtable);
    CALL(DeckCardInfo_SetMode, self, 1);

    {
        uint32_t vtbl = FIELD(uint32_t, edi, 0x00);
        uint32_t fn = FIELD(uint32_t, (void *)vtbl, 0x68);
        CALL_THIS(fn, edi, 0xd9, 0x258, 0);
    }

    ebxPtr = self + 0x1bc;
    FIELD(uint8_t, self, 0x2f6) = 1;
    FIELD(uint32_t, ebxPtr, 0x00) = 0x11;
    FIELD(uint32_t, self, 0x1dc) = (uint32_t)ebp;
    FIELD(uint32_t, ebxPtr, 0x04) = 0x186;
    FIELD(uint32_t, ebxPtr, 0x08) = 0xb4;
    FIELD(uint32_t, ebxPtr, 0x0c) = 0x21a;

    return self;
}
