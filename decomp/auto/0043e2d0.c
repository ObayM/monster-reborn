#include "../decomp.h"

/* constructs a duel-dialog button and initializes the shared dialog singleton on first use */
GAME_FN(0x43e2d0, THISCALL, uint32_t *, DialogButton_Construct,
        (uint32_t *self, uint32_t arg1, uint32_t arg2))
{
    uint32_t argslots[2];
    uint32_t old;

    FIELD(uint32_t, self, 0x08) = 0;
    FIELD(uint32_t, self, 0x04) = ADDR(SharedRef_MouseVtable);
    FIELD(uint32_t, self, 0x10) = 0;
    FIELD(uint32_t, self, 0x0c) = 0;
    FIELD(uint32_t, self, 0x20) = 0;
    FIELD(uint32_t, self, 0x18) = 0;
    FIELD(uint32_t, self, 0x1c) = 0;
    FIELD(uint32_t, self, 0x14) = 0;
    FIELD(uint8_t, self, 0x24) = 1;
    FIELD(uint8_t, self, 0x25) = 0;
    FIELD(uint8_t, self, 0x26) = 0;
    FIELD(uint32_t, self, 0x28) = 0;
    FIELD(uint32_t, self, 0x2c) = 0;
    FIELD(uint32_t, self, 0x30) = arg1;
    FIELD(uint32_t, self, 0x34) = arg2;
    FIELD(uint32_t, self, 0x00) = ADDR(DialogButton_Vtable);

    argslots[0] = arg1;
    argslots[1] = arg2;

    old = DialogButton_PictureRefs;
    DialogButton_PictureRefs = old + 1;

    if (old == 0) {
        uint8_t *obj = (uint8_t *)(uintptr_t)CALL(Mem_Alloc, 0x8c);
        argslots[1] = (uint32_t)(uintptr_t)obj;

        if (obj != 0) {
            CALL(ImageList_ConstructBase, obj);
            CALL(Vector_Construct, obj + 0x5c);
            FIELD(uint32_t, obj, 0x00) = ADDR(ImageList_Vtable);
            FIELD(uint8_t, obj, 0x6c) = 0;
            FIELD(uint32_t, obj, 0x78) = 0;
            FIELD(uint32_t, obj, 0x74) = 0;
            FIELD(uint32_t, obj, 0x70) = 0;
            CALL(Vector_ConstructWithAlloc, obj + 0x7c, (void *)&argslots[0]);
            FIELD(uint32_t, obj, 0x00) = ADDR(Layout_Vtable);
        } else {
            obj = 0;
        }

        DialogButton_Pictures = (uint32_t)(uintptr_t)obj;

        uint32_t str1[4];
        uint32_t str2[4];
        uint32_t local16[4];
        uint32_t r1;
        uint32_t r2;
        uint32_t vtbl;
        uint32_t fn;

        r1 = CALL(String_Construct, str1, (const char *)STR(0x5eba50, "duel/dialog/button_?.txt"),
                       (void *)&argslots[0]);
        r2 = CALL(String_Construct, str2, (const char *)STR(0x5eb5e0, "Mege/y/"),
                       (void *)&argslots[1]);

        CALL(String_Concat, (void *)local16, (void *)(uintptr_t)r2,
                   (void *)(uintptr_t)r1);

        vtbl = FIELD(uint32_t, obj, 0x00);
        fn = *(uint32_t *)(uintptr_t)vtbl;
        CALL_THIS(fn, obj, local16[0], local16[1], local16[2], local16[3]);

        CALL(String_Tidy, str2, 1);
        CALL(String_Tidy, str1, 1);
    }

    {
        uint32_t returned = CALL(Mouse_Get);
        uint32_t local4[4];

        argslots[0] = (uint32_t)(uintptr_t)local4;
        local4[1] = returned;
        local4[0] = ADDR(SharedRef_MouseVtable);
        local4[3] = 0;
        local4[2] = 0;
        CALL(Control_SetMouse, self, local4[0], local4[1], local4[2], local4[3]);
    }

    {
        uint8_t *sing = (uint8_t *)(uintptr_t)DialogButton_Pictures;
        uint32_t tmp;
        uint32_t mgr;
        uint32_t mgr_vtbl;
        uint32_t mgr_fn;

        tmp = FIELD(uint32_t, self, 0x30) << 2;
        argslots[0] = tmp;

        mgr = FIELD(uint32_t, sing, 0x50);
        mgr_vtbl = *(uint32_t *)(uintptr_t)mgr;
        mgr_fn = *(uint32_t *)(uintptr_t)mgr_vtbl;
        CALL_THIS(mgr_fn, (void *)(uintptr_t)mgr, (void *)&argslots[0]);

        {
            uint32_t sing_vtbl = FIELD(uint32_t, sing, 0x00);
            uint32_t sing_fn = *(uint32_t *)(uintptr_t)(sing_vtbl + 8u);
            uint32_t idx;
            uint32_t arr;

            idx = argslots[0];
            CALL_THIS(sing_fn, sing, idx, 0xffffffffu);

            arr = FIELD(uint32_t, sing, 0x28);
            idx = argslots[0];
            *(uint32_t *)(uintptr_t)(arr + idx * 4u) = 0;
        }
    }

    {
        uint8_t *sing;
        uint32_t tmp;
        uint32_t mgr;
        uint32_t mgr_vtbl;
        uint32_t mgr_fn;

        tmp = (FIELD(uint32_t, self, 0x30) << 2) + 1u;
        sing = (uint8_t *)(uintptr_t)DialogButton_Pictures;
        argslots[0] = tmp;

        mgr = FIELD(uint32_t, sing, 0x50);
        mgr_vtbl = *(uint32_t *)(uintptr_t)mgr;
        mgr_fn = *(uint32_t *)(uintptr_t)mgr_vtbl;
        CALL_THIS(mgr_fn, (void *)(uintptr_t)mgr, (void *)&argslots[0]);

        {
            uint32_t sing_vtbl = FIELD(uint32_t, sing, 0x00);
            uint32_t sing_fn = *(uint32_t *)(uintptr_t)(sing_vtbl + 8u);
            uint32_t idx;
            uint32_t arr;

            idx = argslots[0];
            CALL_THIS(sing_fn, sing, idx, 0xffffffffu);

            arr = FIELD(uint32_t, sing, 0x28);
            idx = argslots[0];
            *(uint32_t *)(uintptr_t)(arr + idx * 4u) = 0;
        }
    }

    return self;
}
