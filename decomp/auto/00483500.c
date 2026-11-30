#include "../decomp.h"

/* Factory: allocates and constructs one of 13 object types by index, then stores this->field4 into obj+0xc */
GAME_FN(0x483500, THISCALL, uint32_t, ObjFactory_Create_483500, (uint8_t *self, uint32_t type)) {
    uint8_t *obj = NULL;
    uint8_t *p;
    uint32_t arg = type;

    switch (type) {
    case 0:
        p = (uint8_t *)CALL_CDECL(0x54a1d0, 0xa4);
        if (p) {
            FIELD(uint8_t, p, 8) = 0;
            FIELD(uint32_t, p, 0xc) = 0;
            FIELD(uint32_t, p, 0) = 0x5db238;
            CALL_THIS(0x41ae80, p + 0x18);
            FIELD(uint32_t, p, 0) = 0x5dbc28;
            obj = p;
        }
        break;
    case 1:
        p = (uint8_t *)CALL_CDECL(0x54a1d0, 0x1c);
        if (p) {
            FIELD(uint8_t, p, 8) = 0;
            FIELD(uint32_t, p, 0xc) = 0;
            FIELD(uint32_t, p, 0) = 0x5db238;
            CALL_THIS(0x54b770, p + 0x10);
            FIELD(uint32_t, p, 0) = 0x5dbc08;
            obj = p;
        }
        break;
    case 2:
        p = (uint8_t *)CALL_CDECL(0x54a1d0, 0x1c4);
        if (p) {
            FIELD(uint8_t, p, 8) = 0;
            FIELD(uint32_t, p, 0xc) = 0;
            FIELD(uint32_t, p, 0) = 0x5db238;
            CALL_THIS(0x41ae80, p + 0x24);
            CALL_THIS(0x41ae80, p + 0xb0);
            CALL_THIS(0x484840, p + 0x13c);
            CALL_THIS(0x486070, p + 0x1a4, 0, 0);
            CALL_THIS(0x486120, p + 0x1b4, 0, 0);
            FIELD(uint32_t, p, 0) = 0x5dbbe8;
            obj = p;
        }
        break;
    case 3:
        p = (uint8_t *)CALL_CDECL(0x54a1d0, 0x1348);
        if (p) {
            obj = (uint8_t *)CALL_THIS(0x44c3e0, p);
        }
        break;
    case 4:
        p = (uint8_t *)CALL_CDECL(0x54a1d0, 0x100);
        if (p) {
            CALL_THIS(0x4847e0, p);
            CALL_THIS(0x40fbb0, p + 0x18);
            CALL_THIS(0x483b10, p + 0x2c);
            CALL_THIS(0x448e30, p + 0xd0, 0, 0);
            CALL_THIS(0x486120, p + 0xe0, 0, 0);
            CALL_THIS(0x486070, p + 0xf0, 0, 0);
            FIELD(uint32_t, p, 0) = 0x5dbbc8;
            obj = p;
        }
        break;
    case 5:
        p = (uint8_t *)CALL_CDECL(0x54a1d0, 0x450);
        if (p) {
            CALL_THIS(0x4847e0, p);
            CALL_THIS(0x418560, p + 0x10);
            CALL_THIS(0x47cbe0, p + 0x14);
            CALL_THIS(0x4839b0, p + 0x370, 0, 0xa);
            CALL_THIS(0x41ae80, p + 0x37c);
            CALL_THIS(0x486000, p + 0x444);
            FIELD(uint32_t, p, 0) = 0x5dbb68;
            obj = p;
        }
        break;
    case 6:
        p = (uint8_t *)CALL_CDECL(0x54a1d0, 0x24);
        if (p) {
            CALL_THIS(0x4847e0, p);
            CALL_THIS(0x40fbb0, p + 0x10);
            FIELD(uint32_t, p, 0) = 0x5dbba8;
            obj = p;
        }
        break;
    case 7:
        p = (uint8_t *)CALL_CDECL(0x54a1d0, 0x2bc);
        if (p) {
            CALL_THIS(0x4847e0, p);
            CALL_THIS(0x41ae80, p + 0x10);
            CALL_STD(0x5c3e67, p + 0x104, 0xdc, 2, 0x564860, 0x41aad0);
            FIELD(uint32_t, p, 0) = 0x5dbb88;
            obj = p;
        }
        break;
    case 8:
        p = (uint8_t *)CALL_CDECL(0x54a1d0, 0x61f4);
        if (p) {
            obj = (uint8_t *)CALL_THIS(0x483da0, p);
        }
        break;
    case 9:
        p = (uint8_t *)CALL_CDECL(0x54a1d0, 0x230);
        if (p) {
            CALL_THIS(0x4847e0, p);
            CALL_THIS(0x41ae80, p + 0x1c);
            CALL_THIS(0x48c1b0, p + 0xa8);
            CALL_THIS(0x48cae0, p + 0x16c, 0);
            CALL_THIS(0x486050, p + 0x220, &arg);
            FIELD(uint32_t, p, 0) = 0x5dbb48;
            obj = p;
        }
        break;
    case 10:
        p = (uint8_t *)CALL_CDECL(0x54a1d0, 0x1210);
        if (p) {
            obj = (uint8_t *)CALL_THIS(0x484330, p);
        }
        break;
    case 11:
        p = (uint8_t *)CALL_CDECL(0x54a1d0, 0xc08);
        if (p) {
            obj = (uint8_t *)CALL_THIS(0x484620, p);
        }
        break;
    case 12:
        p = (uint8_t *)CALL_CDECL(0x54a1d0, 0xa4);
        if (p) {
            obj = (uint8_t *)CALL_THIS(0x484720, p);
        }
        break;
    default:
        break;
    }

    FIELD(uint32_t, obj, 0xc) = FIELD(uint32_t, self, 4);
    return (uint32_t)obj;
}
