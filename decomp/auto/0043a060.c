#include "../decomp.h"

static uint32_t StrLen_43a060(const uint8_t *p) {
    uint32_t n = 0;
    while (p[n] != 0) n++;
    return n;
}

/* constructs a duel/fusion list window object and its subobjects */
GAME_FN(0x43a060, THISCALL, uint32_t, DuelList_Construct, (uint32_t self, uint32_t arg1, uint32_t arg2)) {
    uint8_t *o = (uint8_t *)self;
    uint8_t *F = (uint8_t *)guest_frame();
    uint32_t *arg1slot = (uint32_t *)(F + 0x68);
    uint32_t *arg2slot = (uint32_t *)(F + 0x6c);
    uint32_t *slot10 = (uint32_t *)(F + 0x10);
    uint32_t *slot14 = (uint32_t *)(F + 0x14);
    uint32_t *slot18 = (uint32_t *)(F + 0x18);
    uint16_t *local1c = (uint16_t *)(F + 0x1c);
    uint32_t *slot24 = (uint32_t *)(F + 0x24);
    uint8_t *str28 = F + 0x28;
    uint8_t *str38 = F + 0x38;
    uint8_t *str48 = F + 0x48;
    uint32_t temp[4];

    *(uint32_t *)(F + 0x20) = self;
    CALL(ScreenObject_Construct, o, 1);

    *(uint32_t *)(o + 0x00) = ADDR(Popup_Vtable);
    *(uint32_t *)(o + 0x10) = 0;
    *(uint8_t *)(o + 0x18) = 0;
    *(uint8_t *)(o + 0x19) = 0;
    *(uint32_t *)(o + 0x0c) = 0x700;
    *(uint32_t *)(o + 0x14) = 0x100;
    *(uint32_t *)(o + 0x38) = arg2;
    *(uint32_t *)(o + 0x34) = arg1;

    *arg1slot = (uint32_t)(o + 0x40);
    CALL(ImageList_Construct, o + 0x40);
    uint8_t dl = (uint8_t)(*arg1slot);
    *(uint8_t *)(o + 0xbc) = dl;
    CALL(String_Tidy, o + 0xbc, 0);
    *(uint32_t *)(o + 0x40) = ADDR(Layout_Vtable);

    *arg1slot = (uint32_t)(o + 0xcc);
    CALL(ImageList_Construct, o + 0xcc);
    uint8_t al = (uint8_t)(*arg1slot);
    *(uint8_t *)(o + 0x148) = al;
    CALL(String_Tidy, o + 0x148, 0);
    *(uint32_t *)(o + 0xcc) = ADDR(Layout_Vtable);

    CALL(Array_ConstructEach, (uint32_t)(o + 0x158), 0x10, 5, AT_SharedRef_InitEmptyCardView, AT_SharedRef_DestructCardView);
    uint8_t cltmp = (uint8_t)(*arg1slot);
    *(uint32_t *)(o + 0x1ac) = 0;
    *(uint8_t *)(o + 0x1a8) = cltmp;
    *(uint32_t *)(o + 0x1b0) = 0;
    *(uint32_t *)(o + 0x1b4) = 0;

    *arg1slot = (uint32_t)(o + 0x1c0);
    CALL(ScrollBar_ConstructBase, o + 0x1c0);
    CALL(Layout_Construct, o + 0x224);
    *(uint32_t *)(o + 0x1c0) = ADDR(DuelScrollBar_Vtable);
    *(uint32_t *)(o + 0x00) = ADDR(DuelList_Vtable);

    uint32_t retA = CALL(String_Construct, (uint32_t)str38, STR(0x5eba00, "duel/list_icon/list_icon.txt"), (uint32_t)arg1slot);
    uint32_t retB = CALL(String_Construct, (uint32_t)str28, STR(0x5eb5e0, "Mege/y/"), (uint32_t)arg2slot);

    CALL(String_Concat, temp, retB, retA);
    uint32_t vt_cc = *(uint32_t *)(o + 0xcc);
    CALL_THIS(((uint32_t *)vt_cc)[0], o + 0xcc,
              temp[0], temp[1], temp[2], temp[3]);

    CALL(String_Tidy, (uint32_t)str28, 1);
    CALL(String_Tidy, (uint32_t)str38, 1);

    al = (uint8_t)(*arg1slot);
    *(uint32_t *)(o + 0x1b8) = 0;
    *(uint32_t *)(o + 0x3c) = 0;
    *(uint32_t *)(o + 0x1bc) = 0;
    *str28 = al;
    CALL(String_Tidy, (uint32_t)str28, 0);

    uint32_t len0 = StrLen_43a060((const uint8_t *)STR(0x5eb9f4, "duel/list/"));
    CALL(String_AssignN, (uint32_t)str28, STR(0x5eb9f4, "duel/list/"), len0);

    uint32_t list_type = *(uint32_t *)(o + 0x38);
    uint32_t list_code;
    uint32_t list_str;
    if (list_type == 1) {
        list_code = 0xc;
        list_str = STR(0x5eb9dc, "fusionlist");
    } else if (list_type == 2) {
        list_code = 0xd;
        list_str = STR(0x5eb9c4, "selectlist");
    } else if (list_type == 3) {
        list_code = 0xe;
        list_str = STR(0x5eb9e8, "gravelist");
    } else if (list_type == 4) {
        list_code = 0xf;
        list_str = STR(0x5eb9d0, "excludelist");
    } else {
        list_code = 0xffffffff;
        list_str = STR(0x5eb9c4, "selectlist");
    }
    *slot10 = list_code;
    uint32_t list_len = StrLen_43a060((const uint8_t *)list_str);
    CALL(String_AppendN, (uint32_t)str28, list_str, list_len);

    uint8_t gbyte = Duel_Seats;
    uint32_t cmpv = (uint32_t)((uint8_t)(~gbyte)) & 1u;
    uint8_t dl2 = (*(uint32_t *)(o + 0x34) == cmpv) ? (uint8_t)0x32 : (uint8_t)0x31;
    *(uint8_t *)arg1slot = dl2;
    CALL(String_AppendFill, (uint32_t)str28, 1, *arg1slot);

    uint32_t txt_len = StrLen_43a060((const uint8_t *)0x5eb55c);
    CALL(String_AppendN, (uint32_t)str28, 0x5eb55c, txt_len);

    uint32_t src_field = *(uint32_t *)(str28 + 4);
    if (src_field == 0) src_field = ADDR(String_Empty);
    uint32_t ret48 = CALL(String_Construct, (uint32_t)str48, src_field, (uint32_t)arg1slot);
    uint32_t ret38b = CALL(String_Construct, (uint32_t)str38, STR(0x5eb5e0, "Mege/y/"), (uint32_t)arg2slot);

    CALL(String_Concat, temp, ret38b, ret48);
    uint32_t vt40 = *(uint32_t *)(o + 0x40);
    CALL_THIS(((uint32_t *)vt40)[0], o + 0x40,
              temp[0], temp[1], temp[2], temp[3]);

    CALL(String_Tidy, (uint32_t)str38, 1);
    CALL(String_Tidy, (uint32_t)str48, 1);
    CALL(String_Tidy, (uint32_t)str28, 1);

    CALL(DuelList_CollectByKind, o);
    uint32_t count = CALL(DuelList_GetCount, o);

    uint8_t oldflag = *(uint8_t *)(o + 0x1fc);
    *arg2slot = count;
    uint8_t newflag = ((int32_t)count > 5) ? 1 : 0;
    if (oldflag != newflag) {
        *(uint8_t *)(o + 0x1fc) = newflag;
        *(uint32_t *)(o + 0x1f4) = 0xffffffff;
    }

    *(uint32_t *)(o + 0x1c) = GAME_VAR(uint32_t, 0x5db570);
    *(uint32_t *)(o + 0x20) = 0x12c;

    uint8_t al2 = *(uint8_t *)(o + 0x1fc);
    *(uint8_t *)arg1slot = al2;
    uint32_t low = (*arg1slot) & 0xffu;
    uint32_t obj2 = CALL(ImageList_Get, o + 0x40, low);
    uint32_t vt2 = *(uint32_t *)obj2;
    CALL_THIS(((uint32_t *)vt2)[14], obj2, (uint32_t)slot14, (uint32_t)slot18);

    uint32_t v14 = *slot14;
    uint32_t v18 = *slot18;
    *(uint32_t *)(o + 0x2c) = v14;
    uint32_t type_ba = *(uint32_t *)(o + 0x38);
    *(uint32_t *)(o + 0x30) = v18;

    uint32_t p48 = *(uint32_t *)(o + 0x48);
    uint32_t arg_ba = *(uint32_t *)(p48 + 0x10);
    CALL(ScrollBar_LoadLayout, o + 0x1c0, arg_ba, type_ba);

    uint32_t p48b = *(uint32_t *)(o + 0x48);
    uint32_t vt1c0 = *(uint32_t *)(o + 0x1c0);
    uint32_t ecx_val = *(uint32_t *)(p48b + 0x14);
    uint32_t val30 = *(uint32_t *)(o + 0x30);
    int32_t half = ((int32_t)val30) / 2;
    ecx_val -= (uint32_t)half;
    CALL_THIS(((uint32_t *)vt1c0)[3], o + 0x1c0, 0, ecx_val);

    uint32_t count2 = *arg2slot;
    *(uint32_t *)(o + 0x214) = 0;
    if ((int32_t)count2 > 5) {
        uint32_t diff = count2 + 0xfffffffb;
        *(uint32_t *)(o + 0x218) = 0;
        *(uint32_t *)(o + 0x21c) = diff;
        *(uint32_t *)(o + 0x1f4) = 0xffffffff;
    }

    uint32_t type_w = *(uint32_t *)(o + 0x38);
    uint8_t clw = 1;
    if (type_w == 0x29) {
        uint32_t oldarg1 = *(uint32_t *)(o + 0x34);
        clw = 0;
        oldarg1 ^= 1;
        *(uint32_t *)(o + 0x34) = oldarg1;
    }
    uint32_t arg1w = *(uint32_t *)(o + 0x34);
    clw &= 1;
    uint32_t tmpw = ((uint32_t)clw << 14) | ((*slot10) & 0x1f);
    tmpw = (tmpw << 1) | (arg1w & 1);
    *local1c = (uint16_t)tmpw;
    *arg1slot = 0;

    while (1) {
        if ((int32_t)(*arg1slot) >= (int32_t)(*arg2slot)) break;

        uint32_t idx = *arg1slot;
        uint32_t val = CALL(DuelList_GetCard, o, idx);
        *slot10 = val;

        uint32_t alloc = CALL(Mem_Alloc, 0xb8);
        *slot24 = alloc;

        uint32_t obj;
        if (alloc == 0) {
            obj = 0;
        } else {
            obj = CALL(CardView_Construct, (void *)alloc, val);
        }

        uint32_t gc = (uint32_t)CardArt_MiniList;
        uint32_t vt_gc = *(uint32_t *)gc;
        CALL_THIS(((uint32_t *)vt_gc)[2], (void *)gc, *slot10, 0xffffffff);

        uint32_t id = (*arg1slot) + 0x701;
        *(uint8_t *)(obj + 0x21) = 1;
        *(uint32_t *)(obj + 0x0c) = id;
        CALL(CardView_MoveTo, (void *)obj, (uint32_t)local1c);
        CALL(CardView_SnapToSpot, (void *)obj);

        uint32_t elem = (uint32_t)(o + 0x158 + (*arg1slot) * 0x10);
        uint32_t vt_elem = *(uint32_t *)elem;
        CALL_THIS(((uint32_t *)vt_elem)[1], (void *)elem);

        if (obj != 0) {
            *(uint32_t *)(elem + 4) = obj;
            *(uint32_t *)(elem + 0xc) = elem;
            *(uint32_t *)(elem + 8) = elem;
        }

        uint32_t next = (*arg1slot) + 1;
        *(uint8_t *)(obj + 4) = 0;
        *(uint8_t *)(obj + 0x20) = 0;
        *arg1slot = next;
        if (!((int32_t)next < 5)) break;
    }

    return self;
}
