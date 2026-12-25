#include "../decomp.h"

/* constructs the game object and initializes its base and member subobjects */
GAME_FN(0x43f120, THISCALL, uint32_t *, OkDialog_Construct,
        (uint32_t *self, uint32_t arg))
{
    uint8_t *b = (uint8_t *)self;
    uint8_t *p4c;
    uint8_t *p5c;
    uint32_t globalObj;
    uint32_t globalVtbl;
    uint32_t tempRet;
    uint32_t vtbl;
    uint32_t arg1;
    uint32_t arg2;
    uint32_t half;
    int32_t val;
    uint32_t temp[4];
    uint8_t allocByte;

    allocByte = ORIG_STACK(uint8_t, 0x13);

    CALL(ScreenObject_Construct, self, 1);

    *(uint32_t *)(b + 0x00) = ADDR(Popup_Vtable);
    *(uint32_t *)(b + 0x10) = 0;
    *(uint8_t *)(b + 0x18) = 0;
    *(uint8_t *)(b + 0x19) = 0;
    *(uint32_t *)(b + 0x0c) = 0x700;
    *(uint32_t *)(b + 0x14) = 0x100;
    *(uint8_t *)(b + 0x34) = (uint8_t)arg;
    *(uint32_t *)(b + 0x38) = 0;
    *(uint32_t *)(b + 0x3c) = 0;
    *(uint32_t *)(b + 0x40) = 0;

    p4c = b + 0x4c;
    *(uint32_t *)(p4c + 0x04) = 0;
    *(uint32_t *)(p4c + 0x00) = ADDR(SharedRef_TextLayoutVtable);
    *(uint32_t *)(p4c + 0x0c) = 0;
    *(uint32_t *)(p4c + 0x08) = 0;
    *(uint32_t *)(b + 0x48) = ADDR(TextLayoutRef_Vtable);

    globalObj = TextLayout_Factory;
    globalVtbl = *(uint32_t *)globalObj;
    tempRet = CALL_THIS(*(uint32_t *)(globalVtbl + 4), (uint32_t *)globalObj, temp);

    CALL(SharedRef_Assign, p4c, tempRet);

    *(uint32_t *)temp = ADDR(SharedRef_TextLayoutVtable);
    CALL(SharedRef_Release, temp);
    *(uint32_t *)temp = ADDR(SharedRef_BaseVtable);

    p5c = b + 0x5c;
    CALL(ImageList_ConstructBase, p5c);
    CALL(Vector_Construct, p5c + 0x5c);

    *(uint32_t *)(p5c + 0x00) = ADDR(ImageList_Vtable);
    *(uint8_t *)(p5c + 0x6c) = 0;
    *(uint32_t *)(p5c + 0x78) = 0;
    *(uint32_t *)(p5c + 0x74) = 0;
    *(uint32_t *)(p5c + 0x70) = 0;

    CALL(Vector_ConstructWithAlloc, p5c + 0x7c, &allocByte);
    *(uint32_t *)(p5c + 0x00) = ADDR(Layout_Vtable);

    *(uint32_t *)(b + 0x00) = ADDR(Dialog_Vtable);
    CALL(Dialog_LoadText, self, arg, 1);

    CALL(DialogButton_Construct, b + 0xe8, 0, 0);

    arg1 = *(uint32_t *)(b + 0x1c);
    arg2 = *(uint32_t *)(b + 0x20);
    vtbl = *(uint32_t *)(b + 0xe8);
    *(uint32_t *)(b + 0x00) = ADDR(OkDialog_Vtable);
    CALL_THIS(*(uint32_t *)(vtbl + 4), b + 0xe8, arg1, arg2);

    val = *(int32_t *)(b + 0x30);
    vtbl = *(uint32_t *)(b + 0xe8);
    half = (uint32_t)(val / 2);
    CALL_THIS(*(uint32_t *)(vtbl + 0x0c), b + 0xe8, 0, half);

    return self;
}
