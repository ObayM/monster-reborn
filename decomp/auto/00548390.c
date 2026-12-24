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

GAME_FN(0x548390, THISCALL, Obj_548390 *, Obj_Ctor_548390, (Obj_548390 *self, uint32_t arg1, uint32_t arg2)) {
    CALL_THIS(0x547780, self);

    self->vtbl_208 = (void *)0x5da5fc;
    self->vtbl = (void *)0x5dc968;
    self->vtbl_208 = (void *)0x5dc964;
    self->f_228 = arg1;
    self->f_214 = arg2;
    self->f_20c = 0;
    self->f_4a0 = 0;
    self->f_22c = 0;

    {
        uint32_t cnt = GAME_VAR(uint32_t, 0x5f6d50);
        GAME_VAR(uint32_t, 0x5f6d50) = cnt + 1;
        if (cnt == 0) {
            uint8_t was = GAME_VAR(uint8_t, 0x5f6d48);
            GAME_VAR(uint8_t, 0x5f6d48) = 0;
            if (was == 0) {
                GAME_VAR(uint32_t, 0x5f6d4c) = 0;
            } else {
                uint32_t *old = (uint32_t *)GAME_VAR(uint32_t, 0x5f6d4c);
                GAME_VAR(uint32_t, 0x5f6d4c) = 0;
                if (old != 0) {
                    CALL_THIS(((uint32_t *)*old)[0], old, 1);
                }
            }
            uint32_t mem = CALL_CDECL(0x54a1d0, 0x10);
            if (mem != 0) {
                mem = CALL_THIS(0x4a63c0, (void *)mem);
            }
            GAME_VAR(uint32_t, 0x5f6d4c) = mem;
            GAME_VAR(uint8_t, 0x5f6d48) = 1;
        }
    }

    {
        uint32_t cnt = GAME_VAR(uint32_t, 0xa3ee28);
        GAME_VAR(uint32_t, 0xa3ee28) = cnt + 1;
        if (cnt == 0) {
            uint8_t was = GAME_VAR(uint8_t, 0xa3ee20);
            GAME_VAR(uint8_t, 0xa3ee20) = 0;
            if (was == 0) {
                GAME_VAR(uint32_t, 0xa3ee24) = 0;
            } else {
                uint32_t *old = (uint32_t *)GAME_VAR(uint32_t, 0xa3ee24);
                GAME_VAR(uint32_t, 0xa3ee24) = 0;
                if (old != 0) {
                    CALL_THIS(((uint32_t *)*old)[0], old, 1);
                }
            }
            uint32_t mem = CALL_CDECL(0x54a1d0, 8);
            if (mem != 0) {
                mem = CALL_THIS(0x5481c0, (void *)mem);
            }
            GAME_VAR(uint32_t, 0xa3ee24) = mem;
            GAME_VAR(uint8_t, 0xa3ee20) = 1;
        }
    }

    CALL_CDECL(0x493fe0, self != 0 ? (uint32_t)(uintptr_t)self + 0x208 : 0);
    CALL_THIS(0x5486b0, self);
    return self;
}
