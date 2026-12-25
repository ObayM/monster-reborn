/* DirectInput objects */
#include "../types/direct_input.h"

GAME_EMPTY_INIT(0x4a6320, DirectInput_StaticInit)

/* calls an initializer then tail-calls another routine, forwarding its result */
GAME_FN(0x4a6350, CDECLCALL, uint32_t, DirectInput_StaticInitHolder, (void)) {
    CALL(DirectInput_ConstructHolder);
    return CALL(DirectInput_RegisterHolderExit);
}

/* clears two global variables */
GAME_FN(0x4a6360, CDECLCALL, uint32_t, DirectInput_ConstructHolder, (void)) {
    DirectInput_Owned = 0;
    DirectInput_Object = 0;
    return 0;
}

/* registers DirectInput_DestructHolder with the C library's atexit */
GAME_FN(0x4a6370, CDECLCALL, uint32_t, DirectInput_RegisterHolderExit, (void)) {
    return CALL(Exit_Register, AT_DirectInput_DestructHolder);
}

/* one-time guarded cleanup that marks a flag and invokes a virtual cleanup on a global object */
GAME_FN(0x4a6380, THISCALL, uint32_t, DirectInput_DestructHolder, (void *self)) {
    if (DirectInput_HolderExitGuard & 1) {
        return 1;
    }
    DirectInput_HolderExitGuard |= 1;

    if (!DirectInput_Owned) {
        return 1;
    }

    void *obj = (void *)DirectInput_Object;
    if (!obj) {
        return 1;
    }

    return CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, obj, 0), 0), obj, 1);
}

/* constructor: sets vtable, clears fields, sets flag byte based on result of Com_InitThread, then calls init DirectInput_CreateBoth */
typedef struct Obj Obj;

struct Obj {
    void *vtbl;      /* 0x00 */
    uint32_t f4;     /* 0x04 */
    uint32_t f8;     /* 0x08 */
    uint8_t flag;    /* 0x0c */
};
_Static_assert(offsetof(Obj, f4) == 4 && offsetof(Obj, f8) == 8 && offsetof(Obj, flag) == 0xc, "Obj");

GAME_FN(0x4a63c0, THISCALL, Obj *, DirectInput_Construct, (Obj *self)) {
    self->vtbl = (void *)ADDR(DirectInput_Vtable);
    self->f4 = 0;
    self->f8 = 0;
    if (CALL(Com_InitThread) != 0) {
        self->flag = 0;
        CALL(DirectInput_CreateBoth, self);
        return self;
    }
    self->flag = 1;
    CALL(DirectInput_CreateBoth, self);
    return self;
}

GAME_DELETE(0x4a6400, DirectInput_Delete, DirectInput_Destruct)

/* destructor-like teardown: reset vtable, call helpers, free the global library handle */
GAME_FN(0x4a6420, THISCALL, void, DirectInput_Destruct, (DirectInput *self)) {
    self->vtbl = ADDR(DirectInput_Vtable);
    CALL(DirectInput_ReleaseBoth, self);
    CALL(Com_ReleaseThread);
    if (DirectInput_Dll != 0) {
        WIN32(FreeLibrary, DirectInput_Dll);
        DirectInput_Dll = 0;
    }
}

/* releases both stored IDirectInput interfaces (version 3 and 5) and clears each pointer */
GAME_FN(0x4a6450, THISCALL, uint32_t, DirectInput_ReleaseBoth, (DirectInput *self)) {
    uint32_t com = self->version3;
    if (com != 0) {
        CALL_STD(FIELD(uint32_t, FIELD(uint32_t, com, 0), 8), com);
        self->version3 = 0;
    }
    com = self->version5;
    if (com != 0) {
        CALL_STD(FIELD(uint32_t, FIELD(uint32_t, com, 0), 8), com);
        self->version5 = 0;
    }
    return 0;
}

/* One interface for version 3 and one for version 5. */
GAME_FN(0x4a6480, THISCALL, uint32_t, DirectInput_CreateBoth, (DirectInput *self)) {
    CALL(DirectInput_ReleaseBoth, self);
    CALL(DirectInput_CreateVersion, self, &self->version3, 0x300);
    CALL(DirectInput_CreateVersion, self, &self->version5, 0x500);
    return 0;
}

/* Create a DirectInput object via COM, falling back to dinput.dll's DirectInputCreateA */
GAME_FN(0x4a64b0, THISCALL, uint32_t, DirectInput_CreateVersion, (DirectInput *self, uint32_t *ppOut, uint32_t arg)) {
    uint32_t instance = WinApp_Instance;
    if (self->com_ready == 0) {
        return 1;
    }
    if (WIN32(CoCreateInstance, ADDR(Com_ClsidDirectInput8), 0, 1, ADDR(Com_IidDirectInput), ppOut) == 0) {
        uint32_t *obj = (uint32_t *)*ppOut;
        if (obj == NULL) {
            return 2;
        }
        if (CALL_STD(((uint32_t *)*obj)[7], obj, instance, arg) != 0) {  /* IDirectInputA::Initialize */
            return 3;
        }
    } else {
        uint32_t create;
        if (DirectInput_Dll == 0) {
            DirectInput_Dll = WIN32(LoadLibraryA, STR(0x5eca20, "dinput.dll"));
            if (DirectInput_Dll == 0) {
                return 4;
            }
        }
        create = WIN32(GetProcAddress, DirectInput_Dll, ADDR(DirectInput_CreateProcName));
        if (create == 0) {
            return 5;
        }
        if (CALL_STD(create, instance, arg, ppOut, 0) != 0) {
            return 6;
        }
    }
    return 0;
}
