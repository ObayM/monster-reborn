#include "../decomp.h"

/* constructs and lays out the deck filter panel and its seven filter entries */
GAME_FN(0x4621c0, THISCALL, uint32_t *, SortPanel_Construct, (uint32_t *self, uint32_t p1, uint32_t p2, uint32_t p3))
{
    uint8_t *base = (uint8_t *)self;
    uint32_t slot54 = p1;
    uint32_t arg2Slot = p2;
    uint32_t arg3Slot = p3;
    uint32_t strA[4];
    uint32_t strB[4];
    uint32_t buf[4];
    uint32_t outA, outB;

    CALL(Panel_Construct, self);
    CALL(Array_ConstructEach, (uint32_t)(base + 0xf0), 0xc8u, 7u, AT_Button_Construct, AT_Button_Destruct);

    FIELD(uint32_t, base, 0x00) = ADDR(SortPanel_Vtable);
    FIELD(uint32_t, base, 0x9c) = slot54;

    {
        uint8_t emptyAlloc = ORIG_STACK(uint8_t, 0x13);
        uint32_t str1Ptr;
        uint32_t str2Ptr;

        str1Ptr = CALL(String_Construct, (uint32_t)strA, STR(0x5ec3ac, "deck_c/filter.txt"), (uint32_t)&slot54);
        str2Ptr = CALL(String_Construct, (uint32_t)strB, STR(0x5eb5e0, "Mege/y/"), (uint32_t)&emptyAlloc);

        CALL(String_Concat, (uint32_t)buf, str2Ptr, str1Ptr);

        {
            uint32_t subVt = FIELD(uint32_t, base, 0x10);
            uint32_t subFn = *(uint32_t *)subVt;
            CALL_THIS(subFn, base + 0x10, buf[0], buf[1], buf[2], buf[3]);
        }

        CALL(String_Tidy, (uint32_t)strB, 1u);
        CALL(String_Tidy, (uint32_t)strA, 1u);
    }

    FIELD(uint32_t, base, 0x0c) = 0xbb9u;

    for (int32_t i = 0; i < 7; ++i) {
        uint32_t v = CALL(Panel_GetMouse, self);
        uint32_t tmp[4];
        uint32_t sel;
        uint32_t tablePtr;
        uint8_t *item;

        slot54 = (uint32_t)tmp;
        tmp[1] = v;
        tmp[0] = ADDR(SharedRef_InputVtable);
        tmp[3] = 0u;
        tmp[2] = 0u;

        sel = FIELD(uint32_t, base, 0xbc);
        tablePtr = *(uint32_t *)(ADDR(SortPanel_ButtonFiles) + (sel * 7u + (uint32_t)i) * 4u);
        item = base + 0xf0u + (uint32_t)i * 0xc8u;

        CALL(Button_Load, item, tablePtr, tmp[0], tmp[1], tmp[2], tmp[3]);

        FIELD(uint8_t, item, 0x04) = 0u;
        FIELD(uint8_t, item, 0xc5) = 1u;
    }

    FIELD(uint32_t, base, 0x66c) = 0xffffffffu;
    FIELD(uint32_t, base, 0x668) = 0xffffffffu;

    slot54 = FIELD(uint32_t, base, 0xbc);

    {
        uint32_t obj1 = FIELD(uint32_t, base, 0x60);
        uint32_t obj1Vt = *(uint32_t *)obj1;
        uint32_t obj1Fn = *(uint32_t *)obj1Vt;
        CALL_THIS(obj1Fn, obj1, (uint32_t)&slot54);
    }

    {
        uint32_t subVt = FIELD(uint32_t, base, 0x10);
        uint32_t subFn = *(uint32_t *)(subVt + 8u);
        CALL_THIS(subFn, base + 0x10, slot54, 0xffffffffu);
    }

    {
        uint32_t arr1 = FIELD(uint32_t, base, 0x38);
        uint32_t arr2 = FIELD(uint32_t, base, 0x70);
        uint32_t elem;
        uint32_t elemVt;
        uint32_t elemFn;

        *(uint32_t *)(arr1 + slot54 * 4u) = 0u;

        elem = *(uint32_t *)(arr2 + slot54 * 8u + 4u);
        elemVt = *(uint32_t *)elem;
        elemFn = *(uint32_t *)(elemVt + 0x38u);
        CALL_THIS(elemFn, elem, (uint32_t)&outA, (uint32_t)&outB);
    }

    {
        int32_t hA = (int32_t)outA / 2;
        uint32_t nx = arg2Slot - (uint32_t)hA;
        int32_t hB = (int32_t)outB / 2;
        FIELD(uint32_t, base, 0xa0) = nx;
        uint32_t ny = arg3Slot - (uint32_t)hB;
        FIELD(uint32_t, base, 0xa4) = ny;
    }

    CALL(SortPanel_BuildButtons, self);

    FIELD(uint32_t, base, 0xc0) = 0u;
    FIELD(uint32_t, base, 0xc4) = 1u;

    slot54 = 0u;

    {
        uint32_t obj2 = FIELD(uint32_t, base, 0x150);
        uint32_t obj2Vt = *(uint32_t *)obj2;
        uint32_t obj2Fn = *(uint32_t *)obj2Vt;
        CALL_THIS(obj2Fn, obj2, (uint32_t)&slot54);
    }

    {
        uint32_t subVt = FIELD(uint32_t, base, 0x100);
        uint32_t subFn = *(uint32_t *)(subVt + 8u);
        CALL_THIS(subFn, base + 0x100, slot54, 0xffffffffu);
    }

    {
        uint32_t arr1 = FIELD(uint32_t, base, 0x128);
        uint32_t arr2 = FIELD(uint32_t, base, 0x160);
        uint32_t elem;
        uint32_t elemVt;
        uint32_t elemFn;

        *(uint32_t *)(arr1 + slot54 * 4u) = 0u;

        elem = *(uint32_t *)(arr2 + slot54 * 8u + 4u);
        elemVt = *(uint32_t *)elem;
        elemFn = *(uint32_t *)(elemVt + 0x38u);
        CALL_THIS(elemFn, elem, (uint32_t)&arg2Slot, (uint32_t)&arg3Slot);
    }

    {
        int32_t hx = (int32_t)arg2Slot / 2;
        uint32_t fx = FIELD(uint32_t, base, 0x19c) + (uint32_t)hx;
        int32_t hy = (int32_t)arg3Slot / 2;
        uint32_t fy = FIELD(uint32_t, base, 0x1a4) + (uint32_t)hy;
        uint32_t globalThis = Pointer_Object;
        CALL(PointerGlide_Start, globalThis, fx, fy);
    }

    return self;
}
