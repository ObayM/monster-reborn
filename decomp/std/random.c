/* Mersenne Twister and startup tables */
#include "../decomp.h"

/* initializes the global cosines table */
GAME_FN(0x40f130, CDECLCALL, uint32_t, Cosines_StaticInit, (void)) {
    return CALL(Cosines_Init, (void *)ADDR(Cosines_State));
}

GAME_FN(0x40f140, CDECLCALL, uint32_t, Rand_StaticInit, (void)) {
    CALL(Rand_ConstructGlobal);
    return CALL(Rand_RegisterExit);
}

/* constructs the global random number generator object */
GAME_FN(0x40f150, CDECLCALL, uint32_t, Rand_ConstructGlobal, (void)) {
    Rand_Twister[0] = ADDR(Rand_Vtable);
    Rand_TwisterIndex = 0x271;
    return ADDR(Rand_Twister);
}

/* Reads the generator's whole state from a stream. */
GAME_FN(0x40f180, THISCALL, uint32_t, Rand_Load, (uint8_t *self, uint8_t *src)) {
    uint8_t *out = self + 4;
    uint32_t words = 0x270;

    do {
        if (FIELD(uint8_t, src, 0x14) == 0) {
            for (uint32_t i = 0; i < 4; ++i) {
                uint32_t index = FIELD(uint32_t, src, 0x18);
                FIELD(uint32_t, src, 0x18) = index + 1;
                out[i] = *(uint8_t *)(uintptr_t)(FIELD(uint32_t, src, 0x8) + index);
            }
        } else {
            for (uint32_t i = 0; i < 4; ++i) {
                uint32_t pos = FIELD(uint32_t, src, 0xc);
                CALL(Vector_InsertBytes, src + 4, (uint8_t *)(uintptr_t)pos, 1, &out[i]);
            }
        }
        out += 4;
    } while (--words != 0);

    return CALL(ByteBuffer_TransferInt, src, self + 0x9c4);
}

GAME_DELETE(0x40f260, Rand_Delete, Rand_DestructBase)

/* installs the vtable for this object */
GAME_FN(0x40f280, THISCALL, void, Rand_DestructBase, (void *self)) {
    *(uint32_t *)self = ADDR(Rand_BaseVtable);
}

/* scalar deleting destructor: installs vtable, optionally frees the object, returns this */
GAME_FN(0x40f290, THISCALL, uint32_t, Rand_DeleteBase, (uint32_t self, uint32_t flags)) {
    FIELD(uint32_t, self, 0x0) = ADDR(Rand_BaseVtable);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}

/* registers a termination/exit callback via the CRT (atexit-style) */
GAME_FN(0x40f2b0, CDECLCALL, uint32_t, Rand_RegisterExit, (void)) {
    return CALL(Exit_Register, AT_Rand_DestructGlobal);
}

/* thunk: calls void method at Rand_DestructBase on global object Rand_Twister, preserving caller's edx */
GAME_FN(0x40f2c0, FASTCALL, uint32_t, Rand_DestructGlobal, (uint32_t ecx_arg, uint32_t edx_arg)) {
    (void)ecx_arg;
    return CALL_FAST(AT_Rand_DestructBase, ADDR(Rand_Twister), edx_arg);
}
