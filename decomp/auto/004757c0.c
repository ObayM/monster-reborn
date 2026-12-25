#include "../decomp.h"

static uint32_t CStrLen_4757c0(const uint8_t *s)
{
    uint32_t n = 0;
    while (s[n] != 0) {
        ++n;
    }
    return n;
}

/* Makes the window of the given kind and puts it on top. */
GAME_FN(0x4757c0, THISCALL, uint32_t, WindowStack_Open,
        (uint8_t *self, int32_t selector, uint32_t arg2, uint32_t arg3))
{
    uint8_t *fr = (uint8_t *)guest_frame();

    switch (selector) {
    case 1:
    case 2:
    case 7:
    case 8: {
        uint32_t mapped = 0;
        uint32_t alloc;
        uint32_t g;
        uint8_t *obj;
        uint8_t b0;
        uint8_t b1;
        uint32_t len;
        uint32_t chosen;
        uint32_t r;
        uint32_t edx2;
        uint32_t eax2;
        uint32_t p;
        uint32_t tmpA[4] = {0, 0, 0, 0};
        uint32_t tmpB[4] = {0, 0, 0, 0};

        if (selector == 1) {
            mapped = 0;
        } else if (selector == 2) {
            mapped = 1;
        } else if (selector == 7) {
            mapped = 3;
        } else {
            mapped = 4;
        }
        FIELD(uint32_t, fr, 0x68) = mapped;

        alloc = CALL(Mem_Alloc, 0xfec);
        obj = (uint8_t *)alloc;
        FIELD(uint32_t, fr, 0x14) = alloc;

        if (alloc != 0) {
            g = (uint32_t)Mouse_Object;

            CALL(Panel_Construct, obj);
            CALL(ScrollBar_Construct, obj + 0xf0);
            CALL(Surface_Construct, obj + 0x1e0);

            FIELD(uint32_t, obj, 0x264) = 0;
            FIELD(uint32_t, obj, 0x268) = 0xffffffffu;
            CALL(Vector_ConstructWithAlloc, obj + 0x274, fr + 0x70);
            CALL(Vector_ConstructWithAlloc, obj + 0x288, fr + 0x6c);
            CALL(Vector_ConstructWithAlloc, obj + 0x298, fr + 0x13);

            CALL(TextInput_Construct, obj + 0x2a8);
            CALL(Vector_Construct, obj + 0xdc4);

            CALL(SharedRef_ConstructTextStyle, obj + 0xdd4, 0, 0);
            CALL(SharedRef_ConstructTextStyle, obj + 0xde4, 0, 0);

            CALL(Button_Construct, obj + 0xdf4);
            CALL(Button_Construct, obj + 0xebc);

            CALL(TextStyle_ConstructHolder, obj + 0xf84);
            CALL(TextStyle_ConstructHolder, obj + 0xf98);

            CALL(SharedRef_ConstructQuestionWindow, obj + 0xfb4, 0, 0);
            CALL(SharedRef_ConstructNoticeWindow, obj + 0xfc4, 0, 0);
            CALL(SharedRef_ConstructPanel, obj + 0xfd4, 0, 0);

            FIELD(uint32_t, obj, 0x000) = ADDR(ListScreen_Vtable);
            FIELD(uint32_t, obj, 0xfe8) = 0;
            FIELD(uint32_t, obj, 0x09c) = g;
            FIELD(uint32_t, obj, 0x284) = 0;
            FIELD(uint32_t, obj, 0xfe4) = 1;
        }

        b0 = FIELD(uint8_t, fr, 0x70);
        FIELD(uint8_t, fr, 0x18) = b0;
        CALL(String_Tidy, fr + 0x18, 0);

        len = CStrLen_4757c0((const uint8_t *)0x5ec678);
        CALL(String_AssignN, fr + 0x18, (const uint8_t *)0x5ec678, len);

        len = CStrLen_4757c0((const uint8_t *)STR(0x5ebc84, ".ydc"));
        CALL(String_AppendN, fr + 0x18, (const uint8_t *)STR(0x5ebc84, ".ydc"), len);

        r = CALL(Save_IsReadOnly);
        if (r == 0) {
            chosen = 0x5ebb00;
        } else {
            edx2 = (uint32_t)DeckStore_Instance;
            eax2 = FIELD(uint32_t, (uint8_t *)edx2, 0x7c);
            if (eax2 != 0) {
                chosen = eax2;
            } else {
                chosen = ADDR(String_Empty);
            }
        }
        FIELD(uint32_t, fr, 0x70) = chosen;

        b1 = FIELD(uint8_t, fr, 0x70);
        FIELD(uint8_t, fr, 0x38) = b1;
        CALL(String_Tidy, fr + 0x38, 0);

        len = CStrLen_4757c0((const uint8_t *)chosen);
        CALL(String_AssignN, fr + 0x38, (const uint8_t *)chosen, len);

        CALL(String_CopyConstruct, tmpA, fr + 0x38);
        CALL(String_CopyConstruct, tmpB, fr + 0x18);
        CALL(ListScreen_Open, obj, FIELD(uint32_t, fr, 0x68),
                   tmpB[0], tmpB[1], tmpB[2], tmpB[3],
                   tmpA[0], tmpA[1], tmpA[2], tmpA[3],
                   0x190, 0x12c);

        FIELD(uint32_t, obj, 0x0c) = 0xbba;
        FIELD(uint32_t, obj, 0xc0) = 0;
        FIELD(uint32_t, obj, 0xc4) = 1;

        CALL(SharedRef_ConstructPanel, fr + 0x48, 0, 0);
        CALL(SharedRef_Set, fr + 0x48, obj);
        CALL(Vector_InsertPanelRef, self + 0x10, FIELD(uint32_t, self, 0x18), fr + 0x48);
        CALL(SharedRef_DestructPanel, fr + 0x48);

        CALL(String_Tidy, fr + 0x38, 1);
        CALL(String_Tidy, fr + 0x18, 1);

        (void)p;
        return (uint32_t)obj;
    }

    case 3:
    case 4:
    case 6: {
        uint32_t n = 0;
        uint32_t alloc;
        uint32_t edi = 0;
        uint32_t p;

        if (selector == 3) {
            n = 1;
        } else if (selector == 4) {
            n = 2;
        } else {
            n = 3;
        }

        alloc = CALL(Mem_Alloc, 0x1c0);
        FIELD(uint32_t, fr, 0x68) = alloc;

        if (alloc != 0) {
            edi = CALL(NoticeWindow_Construct, (uint8_t *)alloc,
                            (uint32_t)Mouse_Object, n, arg2, arg3);
        }

        CALL(SharedRef_ConstructPanel, fr + 0x48, 0, 0);
        CALL(SharedRef_Set, fr + 0x48, edi);
        CALL(Vector_InsertPanelRef, self + 0x10, FIELD(uint32_t, self, 0x18), fr + 0x48);
        CALL(SharedRef_DestructPanel, fr + 0x48);

        p = FIELD(uint32_t, self, 0x18);
        return FIELD(uint32_t, (uint8_t *)(p - 0xc), 0);
    }

    case 5: {
        uint32_t alloc;
        uint32_t edi = 0;
        uint32_t p;

        alloc = CALL(Mem_Alloc, 0x670);
        FIELD(uint32_t, fr, 0x68) = alloc;

        if (alloc != 0) {
            edi = CALL(SortPanel_Construct, (uint8_t *)alloc,
                            (uint32_t)Mouse_Object, arg2, arg3);
        }

        CALL(SharedRef_ConstructPanel, fr + 0x38, 0, 0);
        CALL(SharedRef_Set, fr + 0x38, edi);
        CALL(Vector_InsertPanelRef, self + 0x10, FIELD(uint32_t, self, 0x18), fr + 0x38);
        FIELD(uint32_t, fr, 0x38) = ADDR(PanelRef_Vtable);
        CALL(SharedRef_Release, fr + 0x38);

        p = FIELD(uint32_t, self, 0x18);
        return FIELD(uint32_t, (uint8_t *)(p - 0xc), 0);
    }

    case 9:
    case 10: {
        uint32_t alloc;
        uint32_t edi = 0;
        uint32_t vt;
        uint32_t fn;
        uint32_t p;

        if (selector == 9) {
            alloc = CALL(Mem_Alloc, 0x288);
            FIELD(uint32_t, fr, 0x68) = alloc;
            if (alloc != 0) {
                edi = CALL(QuestionWindow_Construct, (uint8_t *)alloc,
                                1, (uint32_t)Mouse_Object, arg2, arg3);
            }
        } else {
            alloc = CALL(Mem_Alloc, 0x1c0);
            FIELD(uint32_t, fr, 0x68) = alloc;
            if (alloc != 0) {
                edi = CALL(NoticeWindow_Construct, (uint8_t *)alloc,
                                (uint32_t)Mouse_Object, 4, arg2, arg3);
            }
        }

        CALL(SharedRef_ConstructPanel, fr + 0x18, 0, 0);

        vt = FIELD(uint32_t, fr, 0x18);
        fn = FIELD(uint32_t, (uint8_t *)vt, 4);
        CALL_THIS(fn, fr + 0x18);

        if (edi != 0) {
            FIELD(uint32_t, fr, 0x1c) = edi;
            FIELD(uint32_t, fr, 0x24) = (uint32_t)(fr + 0x18);
            FIELD(uint32_t, fr, 0x20) = (uint32_t)(fr + 0x18);
        }

        CALL(Vector_InsertPanelRef, self + 0x10, FIELD(uint32_t, self, 0x18), fr + 0x18);
        CALL(SharedRef_DestructPanel, fr + 0x18);

        p = FIELD(uint32_t, self, 0x18);
        return FIELD(uint32_t, (uint8_t *)(p - 0xc), 0);
    }

    case 11: {
        uint32_t alloc;
        uint32_t ctor = 0;
        uint32_t p;

        alloc = CALL(Mem_Alloc, 0x1c0);
        FIELD(uint32_t, fr, 0x68) = alloc;

        if (alloc != 0) {
            ctor = CALL(NoticeWindow_Construct, (uint8_t *)alloc,
                             (uint32_t)Mouse_Object, 5, arg2, arg3);
        }

        FIELD(uint32_t, fr, 0x2c) = 0;
        FIELD(uint32_t, fr, 0x28) = ADDR(PanelRef_Vtable);
        FIELD(uint32_t, fr, 0x34) = 0;
        FIELD(uint32_t, fr, 0x30) = 0;

        CALL(SharedRef_Set, fr + 0x28, ctor);
        CALL(Vector_InsertPanelRef, self + 0x10, FIELD(uint32_t, self, 0x18), fr + 0x28);
        CALL(SharedRef_DestructPanel, fr + 0x28);

        p = FIELD(uint32_t, self, 0x18);
        return FIELD(uint32_t, (uint8_t *)(p - 0xc), 0);
    }

    default:
        return 0;
    }
}
