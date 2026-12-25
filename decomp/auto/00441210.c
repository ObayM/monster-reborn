#include "../decomp.h"

static uint32_t Frd32(uint32_t a) { return *(const uint32_t *)a; }
static void Fwr32(uint32_t a, uint32_t v) { *(uint32_t *)a = v; }
static void Fwr8(uint32_t a, uint8_t v) { *(uint8_t *)a = v; }

/* Constructor: initializes the object, shared references, global file objects and strings. */
GAME_FN(0x441210, THISCALL, uint32_t, DiscardDialog_Construct, (uint32_t self, uint32_t arg))
{
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t tmp[4] = {0};
    uint32_t buf1;
    uint32_t edi, ebp, obj, vtbl, fn, ret, old, len;

    buf1 = (uint32_t)(frame + 0x1c);

    CALL(ScreenObject_Construct, self, 1);

    Fwr32(self + 0x00, 0x5dac44);
    Fwr32(self + 0x10, 0);
    Fwr8(self + 0x18, 0);
    Fwr8(self + 0x19, 0);
    Fwr32(self + 0x0c, 0x700);
    Fwr32(self + 0x14, 0x100);

    Fwr8(self + 0x34, (uint8_t)arg);
    CALL(String_Tidy, self + 0x34, 0);

    edi = self + 0x48;
    Fwr32(edi, 0x5da8dc);
    ebp = edi + 4;
    CALL(SharedRef_InitTextLayout, ebp, 0, 0);
    Fwr32(edi, 0x5da8b4);

    obj = TextLayout_Factory;
    vtbl = Frd32(obj);
    fn = Frd32(vtbl + 4);
    ret = CALL_THIS(fn, obj, buf1);
    CALL(SharedRef_Assign, ebp, ret);
    CALL(SharedRef_DestructTextLayout, buf1);

    CALL(Layout_Construct, self + 0x5c);
    Fwr32(self, 0x5dad30);
    CALL(Dialog_LoadText, self, arg, 0);

    Fwr32(self + 0xe8, 0x5da888);

    old = CardArt_Users;
    CardArt_Users = old + 1;

    if (old == 0) {
        edi = CALL(Mem_Alloc, 0x8c);
        if (edi != 0) {
            CALL(ImageList_Construct, edi);
            CALL(Vector_ConstructWithAlloc, edi + 0x7c, (uint32_t)(frame + 0x3c));
            Fwr32(edi, 0x5da45c);
        } else {
            edi = 0;
        }
        CardArt_FullList = (Layout *)(edi);

        edi = CALL(Mem_Alloc, 0x8c);
        if (edi != 0) {
            CALL(ImageList_Construct, edi);
            CALL(Vector_ConstructWithAlloc, edi + 0x7c, (uint32_t)(frame + 0x12));
            Fwr32(edi, 0x5da45c);
        } else {
            edi = 0;
        }
        CardArt_MiniList = (Layout *)(edi);

        Fwr8((uint32_t)tmp, (uint8_t)arg);
        CALL(String_Tidy, (uint32_t)tmp, 0);

        len = 0;
        while (*((const uint8_t *)(0x5eb89c + len)) != 0) {
            len++;
        }
        CALL(String_AssignN, (uint32_t)tmp, STR(0x5eb89c, "Mege/card/list_card.txt"), len);

        obj = (uint32_t)CardArt_FullList;
        vtbl = Frd32(obj);
        fn = Frd32(vtbl);
        CALL_THIS(fn, obj, tmp[0], tmp[1], tmp[2], tmp[3]);

        CALL(String_Construct, (uint32_t)tmp, STR(0x5eb884, "Mege/mini/list_card.txt"), (uint32_t)(frame + 0x13));

        obj = (uint32_t)CardArt_MiniList;
        vtbl = Frd32(obj);
        fn = Frd32(vtbl);
        CALL_THIS(fn, obj, tmp[0], tmp[1], tmp[2], tmp[3]);

        obj = CALL(ImageList_Get, (uint32_t)CardArt_FullList, 0);
        vtbl = Frd32(obj);
        fn = Frd32(vtbl + 0x38);
        CALL_THIS(fn, obj, 0x5f2ffc, 0x5f3000);

        obj = CALL(ImageList_Get, (uint32_t)CardArt_MiniList, 0);
        vtbl = Frd32(obj);
        fn = Frd32(vtbl + 0x38);
        CALL_THIS(fn, obj, 0x5f3004, 0x5f3008);
    }

    ret = Frd32(self + 0x30) + 0x28;
    obj = Frd32(self + 0x2c);
    Fwr32(self, 0x5dae50);
    CALL(Dialog_FitSize, self, obj, ret);

    return self;
}
