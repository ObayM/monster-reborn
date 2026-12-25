#include "../decomp.h"

/* constructor: initializes base, vtables and fields, sets up two refcounted global singletons, then notifies a registry */
typedef struct Obj_548390 {
    void *vtbl;             /* 0x00 */
    uint8_t pad_04[0x204];  /* 0x04 */
    void *vtbl_208;         /* 0x208 */
    uint8_t f_20c;          /* 0x20c */
    uint8_t pad_20d[7];     /* 0x20d */
    uint32_t f_214;         /* 0x214 */
    uint8_t pad_218[0x10];  /* 0x218 */
    uint32_t f_228;         /* 0x228 */
    uint32_t f_22c;         /* 0x22c */
    uint8_t pad_230[0x270]; /* 0x230 */
    uint8_t f_4a0;          /* 0x4a0 */
} Obj_548390;
_Static_assert(offsetof(Obj_548390, vtbl) == 0x00 &&
               offsetof(Obj_548390, vtbl_208) == 0x208 &&
               offsetof(Obj_548390, f_20c) == 0x20c &&
               offsetof(Obj_548390, f_214) == 0x214 &&
               offsetof(Obj_548390, f_228) == 0x228 &&
               offsetof(Obj_548390, f_22c) == 0x22c &&
               offsetof(Obj_548390, f_4a0) == 0x4a0, "Obj_548390");

GAME_FN(0x548390, THISCALL, Obj_548390 *, DirectPad_Construct, (Obj_548390 *self, uint32_t arg1, uint32_t arg2)) {
    CALL(PadDevice_Construct, self);

    self->vtbl_208 = (void *)ADDR(MessageHandler_Vtable);
    self->vtbl = (void *)ADDR(DirectPad_Vtable);
    self->vtbl_208 = (void *)ADDR(DirectPad_MessageVtable);
    self->f_228 = arg1;
    self->f_214 = arg2;
    self->f_20c = 0;
    self->f_4a0 = 0;
    self->f_22c = 0;

    {
        uint32_t cnt = DirectInput_Users;
        DirectInput_Users = cnt + 1;
        if (cnt == 0) {
            uint8_t was = DirectInput_Owned;
            DirectInput_Owned = 0;
            if (was == 0) {
                DirectInput_Object = 0;
            } else {
                uint32_t *old = (uint32_t *)DirectInput_Object;
                DirectInput_Object = 0;
                if (old != 0) {
                    CALL_THIS(((uint32_t *)*old)[0], old, 1);
                }
            }
            uint32_t mem = CALL(Mem_Alloc, 0x10);
            if (mem != 0) {
                mem = CALL(DirectInput_Construct, (void *)mem);
            }
            DirectInput_Object = mem;
            DirectInput_Owned = 1;
        }
    }

    {
        uint32_t cnt = Pad_ListUsers;
        Pad_ListUsers = cnt + 1;
        if (cnt == 0) {
            uint8_t was = Pad_ListOwned;
            Pad_ListOwned = 0;
            if (was == 0) {
                Pad_List = 0;
            } else {
                uint32_t *old = (uint32_t *)Pad_List;
                Pad_List = 0;
                if (old != 0) {
                    CALL_THIS(((uint32_t *)*old)[0], old, 1);
                }
            }
            uint32_t mem = CALL(Mem_Alloc, 8);
            if (mem != 0) {
                mem = CALL(PadList_Construct, (void *)mem);
            }
            Pad_List = mem;
            Pad_ListOwned = 1;
        }
    }

    CALL(WindowHandlers_AddForCurrentThread, self != 0 ? (uint32_t)(uintptr_t)self + 0x208 : 0);
    CALL(DirectPad_Open, self);
    return self;
}
