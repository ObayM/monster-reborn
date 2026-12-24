#include "../decomp.h"

/* constructs the game object and initializes its base and member subobjects */
GAME_FN(0x43f120, THISCALL, uint32_t *, Object_Construct_43f120,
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

    CALL_THIS(0x45cf80, self, 1);

    *(uint32_t *)(b + 0x00) = 0x5dac44;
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
    *(uint32_t *)(p4c + 0x00) = 0x5da9f0;
    *(uint32_t *)(p4c + 0x0c) = 0;
    *(uint32_t *)(p4c + 0x08) = 0;
    *(uint32_t *)(b + 0x48) = 0x5da8b4;

    globalObj = GAME_VAR(uint32_t, 0x5f33d4);
    globalVtbl = *(uint32_t *)globalObj;
    tempRet = CALL_THIS(*(uint32_t *)(globalVtbl + 4), (uint32_t *)globalObj, temp);

    CALL_THIS(0x4433f0, p4c, tempRet);

    *(uint32_t *)temp = 0x5da9f0;
    CALL_THIS(0x443050, temp);
    *(uint32_t *)temp = 0x5da448;

    p5c = b + 0x5c;
    CALL_THIS(0x417f80, p5c);
    CALL_THIS(0x44c710, p5c + 0x5c);

    *(uint32_t *)(p5c + 0x00) = 0x5da4b0;
    *(uint8_t *)(p5c + 0x6c) = 0;
    *(uint32_t *)(p5c + 0x78) = 0;
    *(uint32_t *)(p5c + 0x74) = 0;
    *(uint32_t *)(p5c + 0x70) = 0;

    CALL_THIS(0x486050, p5c + 0x7c, &allocByte);
    *(uint32_t *)(p5c + 0x00) = 0x5da45c;

    *(uint32_t *)(b + 0x00) = 0x5dad30;
    CALL_THIS(0x487e70, self, arg, 1);

    CALL_THIS(0x43e2d0, b + 0xe8, 0, 0);

    arg1 = *(uint32_t *)(b + 0x1c);
    arg2 = *(uint32_t *)(b + 0x20);
    vtbl = *(uint32_t *)(b + 0xe8);
    *(uint32_t *)(b + 0x00) = 0x5dacf8;
    CALL_THIS(*(uint32_t *)(vtbl + 4), b + 0xe8, arg1, arg2);

    val = *(int32_t *)(b + 0x30);
    vtbl = *(uint32_t *)(b + 0xe8);
    half = (uint32_t)(val / 2);
    CALL_THIS(*(uint32_t *)(vtbl + 0x0c), b + 0xe8, 0, half);

    return self;
}
