#include "../decomp.h"

/* Processes deck/UI entries, updates dialog text, and releases temporary shared/string objects. */
typedef struct TempRef {
    uint32_t vtbl; /* 0x00 */
    uint32_t obj;  /* 0x04 */
    uint32_t next; /* 0x08 */
    uint32_t prev; /* 0x0c */
} TempRef;
_Static_assert(offsetof(TempRef, vtbl) == 0x00 &&
               offsetof(TempRef, obj)  == 0x04 &&
               offsetof(TempRef, next) == 0x08 &&
               offsetof(TempRef, prev) == 0x0c, "TempRef");

GAME_FN(0x474ca0, THISCALL, void, WarningWindow_FillText, (uint32_t self, uint32_t p0, uint32_t p1, uint32_t p2, uint32_t p3)) {
    uint32_t strObj[4];
    TempRef ref;
    int32_t count;
    int32_t i;
    uint32_t esi;
    uint32_t ui;
    uint32_t vt;
    uint32_t fn;
    uint32_t text;
    uint32_t ret590;
    uint32_t ptr;
    int32_t raw;
    int32_t quot;
    int32_t rem;
    uint32_t xx;
    uint32_t yy;
    uint32_t len;
    uint32_t eax;
    uint32_t object;
    int32_t ret40;
    uint32_t ret417;
    uint32_t out10;
    uint32_t out14;
    int32_t halfW;
    int32_t halfH;
    uint32_t posX;
    uint32_t posY;
    uint32_t val0;
    uint32_t val1;
    uint32_t val3;
    uint32_t val4;
    int32_t diff;
    uint32_t nextRef;
    uint32_t prevRef;
    uint32_t strPtr;

    strObj[0] = p0;
    strObj[1] = p1;
    strObj[2] = p2;
    strObj[3] = p3;

    CALL(Vector_EraseRefs, self + 0xdc,
              *(uint32_t *)(self + 0xe0),
              *(uint32_t *)(self + 0xe4));

    count = *(int32_t *)(ADDR(WarningWindow_ButtonCounts) + (uint32_t)*(int32_t *)(self + 0xbc) * 4);
    if (count > 0) {
        i = 0;
        esi = self + 0x1e8;
        do {
            ret590 = CALL(Panel_GetMouse, self);
            text = *(uint32_t *)(ADDR(WarningWindow_TextPointers) +
                                 ((uint32_t)*(int32_t *)(self + 0xbc) + (uint32_t)i) * 4);
            CALL(Button_Load, esi, text, ADDR(InputRef_Vtable), ret590, 0, 0);

            ptr = *(uint32_t *)(esi + 0x18);
            raw = *(int32_t *)(ptr + 4);
            quot = raw / 1000;
            rem = raw % 1000;

            xx = *(uint32_t *)(self + 0xa4) + (uint32_t)rem;
            yy = *(uint32_t *)(self + 0xa0) + (uint32_t)quot;

            vt = *(uint32_t *)esi;
            fn = *(uint32_t *)(vt + 0x10);
            CALL_THIS(fn, esi, yy, xx);

            *(uint32_t *)(esi + 0x0c) = 0xbbc;
            *(uint8_t *)(esi + 0xc3) = 1;
            CALL(Panel_AddButton, self, esi);

            *(uint8_t *)(esi + 0x04) = 0;
            i++;
            esi += 0xc8;
            count = *(int32_t *)(ADDR(WarningWindow_ButtonCounts) + (uint32_t)*(int32_t *)(self + 0xbc) * 4);
        } while (i < count);
    }

    ui = self + 0xf0;
    CALL_THIS(AT_Trunk_BeforeAdd, ui);

    if (*(uint8_t *)(ui + 0x3c) != 1) {
        *(uint8_t *)(ui + 0x3c) = 1;
        *(uint32_t *)(ui + 0x34) = 0xffffffff;
    }

    vt = *(uint32_t *)ui;
    fn = *(uint32_t *)(vt + 4);
    CALL_THIS(fn, ui,
              *(uint32_t *)(self + 0xa0) + 0x11b,
              *(uint32_t *)(self + 0xa4) + 0x29);

    len = 0;
    while (*(uint8_t *)(ADDR(WarningWindow_HrTag) + len) != 0) {
        len++;
    }
    CALL(String_AppendN, (uint32_t)strObj, STR(0x5ebe8c, "<HR>"), len);

    CALL(TextLayout_CreateStyle, (uint32_t)&ref);

    eax = strObj[1];
    if (eax == 0) {
        eax = ADDR(String_Empty);
    }
    CALL(TextStyle_SetText, ref.obj, eax);

    object = ref.obj;
    ret40 = (int32_t)CALL(Language_AdjustId, 0);
    *(uint32_t *)(object + 0x1c) = (uint32_t)ret40;

    CALL(TextStyle_SetSize, ref.obj, 0x0e);

    eax = ref.obj;
    *(uint32_t *)(eax + 0x04) = 0xdc;
    *(uint32_t *)(eax + 0x08) = 0;
    *(uint32_t *)(eax + 0x0c) = 0;
    *(uint8_t *)(eax + 0x58) = 0;
    *(uint32_t *)(eax + 0x24) = 0x101010;

    esi = self + 0x2b4;

    vt = *(uint32_t *)esi;
    fn = *(uint32_t *)(vt + 4);
    CALL_THIS(fn, esi, ref.obj);

    vt = *(uint32_t *)esi;
    fn = *(uint32_t *)(vt + 0x0c);
    CALL_THIS(fn, esi);

    vt = *(uint32_t *)esi;
    fn = *(uint32_t *)(vt + 0x10);
    CALL_THIS(fn, esi, 0xffffffff);

    vt = *(uint32_t *)esi;
    fn = *(uint32_t *)(vt + 0x08);
    eax = CALL_THIS(fn, esi);

    eax += 0x18;
    val0 = *(uint32_t *)eax;
    val1 = *(uint32_t *)(eax + 0x04);
    val3 = *(uint32_t *)(eax + 0x08);
    val4 = *(uint32_t *)(eax + 0x0c);
    (void)val0;
    (void)val3;

    diff = (int32_t)(val4 - val1);
    if (diff > 0x61) {
        *(uint32_t *)(ui + 0x58) = 0;
        *(uint32_t *)(ui + 0x5c) = val4 - 0x61;
    } else if (*(uint8_t *)(ui + 0x3c) != 0) {
        *(uint8_t *)(ui + 0x3c) = 0;
        *(uint32_t *)(ui + 0x34) = 0xffffffff;
    }

    ret417 = CALL(ImageList_Get, self + 0x1f8, 0);
    vt = *(uint32_t *)ret417;
    fn = *(uint32_t *)(vt + 0x38);
    CALL_THIS(fn, ret417, (uint32_t)&out10, (uint32_t)&out14);

    halfW = (int32_t)out10 / 2;
    halfH = (int32_t)out14 / 2;
    posX = *(uint32_t *)(self + 0x294) + (uint32_t)halfW;
    posY = *(uint32_t *)(self + 0x29c) + (uint32_t)halfH;

    CALL(PointerGlide_Start, Pointer_Object, posX, posY);

    ref.vtbl = (ADDR(TextLayoutRef_BaseVtable) + 0x28);
    nextRef = ref.next;
    if (nextRef != 0) {
        if (nextRef == (uint32_t)&ref) {
            object = ref.obj;
            if (object != 0) {
                vt = *(uint32_t *)object;
                fn = *(uint32_t *)vt;
                CALL_THIS(fn, object, 1);
            }
        } else {
            prevRef = ref.prev;
            *(uint32_t *)(nextRef + 0x0c) = prevRef;
            *(uint32_t *)(prevRef + 0x08) = nextRef;
        }
        ref.prev = 0;
        ref.next = 0;
    }

    strPtr = strObj[1];
    ref.obj = 0;
    ref.vtbl = ADDR(BaseRef_Vtable);

    if (strPtr != 0) {
        uint8_t c = *(uint8_t *)(strPtr - 1);
        if (c == 0 || c == 0xff) {
            CALL(Mem_Free, strPtr - 1);
        } else {
            *(uint8_t *)(strPtr - 1) = (uint8_t)(c - 1);
        }
    }
}
