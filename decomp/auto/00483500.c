#include "../decomp.h"

/* Creates one of 13 game object types by index, stamps the owner pointer at offset 0xc and returns it */
GAME_FN(0x483500, THISCALL, uint32_t, Object_CreateByType_483500, (uint32_t owner, uint32_t typeIdx)) {
    uint32_t obj;
    uint32_t result = 0;

    switch (typeIdx) {
    case 0:
        obj = CALL_CDECL(0x54a1d0, 0xa4);
        if (obj != 0) {
            *(uint8_t *)(obj + 8) = 0;
            *(uint32_t *)(obj + 0xc) = 0;
            *(uint32_t *)obj = 0x5db238;
            CALL_THIS(0x41ae80, obj + 0x18);
            *(uint32_t *)obj = 0x5dbc28;
            result = obj;
        }
        break;
    case 1:
        obj = CALL_CDECL(0x54a1d0, 0x1c);
        if (obj != 0) {
            *(uint8_t *)(obj + 8) = 0;
            *(uint32_t *)(obj + 0xc) = 0;
            *(uint32_t *)obj = 0x5db238;
            CALL_THIS(0x54b770, obj + 0x10);
            *(uint32_t *)obj = 0x5dbc08;
            result = obj;
        }
        break;
    case 2:
        obj = CALL_CDECL(0x54a1d0, 0x1c4);
        if (obj != 0) {
            *(uint8_t *)(obj + 8) = 0;
            *(uint32_t *)(obj + 0xc) = 0;
            *(uint32_t *)obj = 0x5db238;
            CALL_THIS(0x41ae80, obj + 0x24);
            CALL_THIS(0x41ae80, obj + 0xb0);
            CALL_THIS(0x484840, obj + 0x13c);
            CALL_THIS(0x486070, obj + 0x1a4, 0, 0);
            CALL_THIS(0x486120, obj + 0x1b4, 0, 0);
            *(uint32_t *)obj = 0x5dbbe8;
            result = obj;
        }
        break;
    case 3:
        obj = CALL_CDECL(0x54a1d0, 0x1348);
        if (obj != 0) {
            result = CALL_THIS(0x44c3e0, obj);
        }
        break;
    case 4:
        obj = CALL_CDECL(0x54a1d0, 0x100);
        if (obj != 0) {
            CALL_THIS(0x4847e0, obj);
            CALL_THIS(0x40fbb0, obj + 0x18);
            CALL_THIS(0x483b10, obj + 0x2c);
            CALL_THIS(0x448e30, obj + 0xd0, 0, 0);
            CALL_THIS(0x486120, obj + 0xe0, 0, 0);
            CALL_THIS(0x486070, obj + 0xf0, 0, 0);
            *(uint32_t *)obj = 0x5dbbc8;
            result = obj;
        }
        break;
    case 5:
        obj = CALL_CDECL(0x54a1d0, 0x450);
        if (obj != 0) {
            CALL_THIS(0x4847e0, obj);
            CALL_THIS(0x418560, obj + 0x10);
            CALL_THIS(0x47cbe0, obj + 0x14);
            CALL_THIS(0x4839b0, obj + 0x370, 0, 10);
            CALL_THIS(0x41ae80, obj + 0x37c);
            CALL_THIS(0x486000, obj + 0x444);
            *(uint32_t *)obj = 0x5dbb68;
            result = obj;
        }
        break;
    case 6:
        obj = CALL_CDECL(0x54a1d0, 0x24);
        if (obj != 0) {
            CALL_THIS(0x4847e0, obj);
            CALL_THIS(0x40fbb0, obj + 0x10);
            *(uint32_t *)obj = 0x5dbba8;
            result = obj;
        }
        break;
    case 7:
        obj = CALL_CDECL(0x54a1d0, 0x2bc);
        if (obj != 0) {
            CALL_THIS(0x4847e0, obj);
            CALL_THIS(0x41ae80, obj + 0x10);
            CALL_STD(0x5c3e67, obj + 0x104, 0xdc, 2, 0x564860, 0x41aad0);
            *(uint32_t *)obj = 0x5dbb88;
            result = obj;
        }
        break;
    case 8:
        obj = CALL_CDECL(0x54a1d0, 0x61f4);
        if (obj != 0) {
            result = CALL_THIS(0x483da0, obj);
        }
        break;
    case 9:
        obj = CALL_CDECL(0x54a1d0, 0x230);
        if (obj != 0) {
            uint32_t src[4];
            CALL_THIS(0x4847e0, obj);
            CALL_THIS(0x41ae80, obj + 0x1c);
            CALL_THIS(0x48c1b0, obj + 0xa8);
            CALL_THIS(0x48cae0, obj + 0x16c, 0);
            src[0] = typeIdx;
            src[1] = ORIG_STACK(uint32_t, 0x20);
            src[2] = ORIG_STACK(uint32_t, 0x24);
            src[3] = ORIG_STACK(uint32_t, 0x28);
            CALL_THIS(0x486050, obj + 0x220, (uint32_t)(uintptr_t)src);
            *(uint32_t *)obj = 0x5dbb48;
            result = obj;
        }
        break;
    case 10:
        obj = CALL_CDECL(0x54a1d0, 0x1210);
        if (obj != 0) {
            result = CALL_THIS(0x484330, obj);
        }
        break;
    case 11:
        obj = CALL_CDECL(0x54a1d0, 0xc08);
        if (obj != 0) {
            result = CALL_THIS(0x484620, obj);
        }
        break;
    case 12:
        obj = CALL_CDECL(0x54a1d0, 0xa4);
        if (obj != 0) {
            result = CALL_THIS(0x484720, obj);
        }
        break;
    default:
        result = 0;
        break;
    }

    *(uint32_t *)(uintptr_t)(result + 0xc) = *(uint32_t *)(uintptr_t)(owner + 4);
    return result;
}
