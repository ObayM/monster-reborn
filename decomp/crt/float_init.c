/* Processor checks */
#include "../decomp.h"

/* forwards two size arguments (0x10000, 0x30000) to another allocator/initializer */
GAME_FN(0x5c7384, CDECLCALL, uint32_t, Float_SetDefaultPrecision, (void)) {
    return CALL(FloatControl_Set, 0x10000, 0x30000);
}

/* the runtime's test for the Pentium's faulty division */
GAME_FN(0x5c7396, CDECLCALL, uint32_t, Crt_HasDivideBug, (void))
{
    double y = Crt_DivideTestDivisor, x = Crt_DivideBugX;
    volatile double rest = x - (x87)x / y * y;
    return rest > Crt_DivideBugEpsilon;
}

/* calls IsProcessorFeaturePresent(0) if KERNEL32 exports it, else falls back to the CRT routine at Crt_HasDivideBug */
GAME_FN(0x5c73d4, CDECLCALL, uint32_t, CRT_IsProcessorFeaturePresent, (void)) {
    uint32_t module = WIN32(GetModuleHandleA, (uint32_t)STR(0x5dde54, "KERNEL32"));
    if (module != 0) {
        uint32_t fn = WIN32(GetProcAddress, module, ADDR(Crt_ProcessorFeatureName));
        if (fn != 0) return CALL_STD(fn, 0);
    }
    return CALL(Crt_HasDivideBug);
}

/* clears the floating point exception mask bit, then sets the control word */
GAME_FN(0x5cce48, CDECLCALL, uint32_t, FloatControl_Set, (uint32_t mode, uint32_t flags)) {
    return CALL_CDECL(0x5cce13, mode, flags & 0xfff7ffff);
}

/* converts C runtime _controlfp-style bits (_MCW_PC/_MCW_RC/_MCW_IC/exception masks) to x87 hardware control word bits */
GAME_FN(0x5cce5e, CDECLCALL, uint32_t, FloatControl_ToHardware, (uint32_t flags)) {
    uint32_t hw = 0;
    uint32_t mask;

    if (flags & 1) hw = 0x10;
    if (flags & 4) hw |= 8;
    if (flags & 8) hw |= 4;
    if (flags & 0x10) hw |= 2;
    if (flags & 0x20) hw |= 1;
    if (flags & 2) hw |= 0x80000;
    mask = (flags & 0xffff) & 0xc00;
    if (mask != 0) {
        if (mask == 0x400) hw |= 0x100;
        else if (mask == 0x800) hw |= 0x200;
        else if (mask == 0xc00) hw |= 0x300;
    }
    mask = (flags & 0xffff) & 0x300;
    if (mask == 0) hw |= 0x20000;
    else if (mask == 0x200) hw |= 0x10000;
    if (flags & 0x1000) hw |= 0x40000;
    return hw;
}

/* converts x87 hardware control word bits back to the C runtime _controlfp-style flags */
GAME_FN(0x5ccef0, CDECLCALL, uint32_t, FloatControl_FromHardware, (uint32_t hw)) {
    uint32_t flags = 0;
    uint32_t mask;

    if (hw & 0x10) flags = 1;
    if (hw & 0x8) flags |= 4;
    if (hw & 0x4) flags |= 8;
    if (hw & 0x2) flags |= 0x10;
    if (hw & 0x1) flags |= 0x20;
    if (hw & 0x80000) flags |= 2;
    mask = hw & 0x300;
    if (mask != 0) {
        if (mask == 0x100) flags |= 0x400;
        else if (mask == 0x200) flags |= 0x800;
        else if (mask == 0x300) flags |= 0xc00;
    }
    mask = hw & 0x30000;
    if (mask == 0) flags |= 0x300;
    else if (mask == 0x10000) flags |= 0x200;
    if (hw & 0x40000) flags |= 0x1000;
    return flags;
}
