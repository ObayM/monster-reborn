/* Std::_Lockit critical section */
#include "../decomp.h"

/* runs the two static constructors */
GAME_FN(0x5c1dea, CDECLCALL, uint32_t, Crt_InitStatics, (void))
{
    if (!(StaticInit_Guard & 1)) StaticInit_Guard |= 1;
    CALL(Crt_RegisterStaticCallback);
    if (!(StaticInit_Guard2 & 1)) StaticInit_Guard2 |= 1;
    guest_shift(4);   /* a jmp */
    return CALL(Crt_RegisterStaticObject);
}

/* registers the do-nothing static initializer with the C library's atexit */
GAME_FN(0x5c1e14, CDECLCALL, uint32_t, Crt_RegisterStaticCallback, (void)) {
    return CALL(Exit_Register, AT_Static_DoNothing);
}

/* registers an unnamed static initializer with the C library's atexit */
GAME_FN(0x5c1e20, CDECLCALL, uint32_t, Crt_RegisterStaticObject, (void)) {
    return CALL(Exit_Register, 0x5c1e2c);
}

/* enters the global critical section, creating it on first use and waiting while another thread builds it */
GAME_FN(0x5c1e2d, THISCALL, uint32_t, CritSec_Enter, (uint32_t self)) {
    if (Lockit_State == 2) {
        WIN32(EnterCriticalSection, ADDR(Lockit_CritSec));
        return self;
    }
    if (Lockit_State == 0) {
        uint32_t previous = WIN32(InterlockedExchange, ADDR(Lockit_State), 1);
        if (previous == 0) {
            WIN32(InitializeCriticalSection, ADDR(Lockit_CritSec));
            CALL(Exit_Register, AT_CritSec_DeleteAtExit);
            Lockit_State = 2;
            WIN32(EnterCriticalSection, ADDR(Lockit_CritSec));
            return self;
        }
        if (previous == 2) {
            Lockit_State = 2;
        }
    }
    while (Lockit_State == 1) {
        WIN32(Sleep, 1);
    }
    if (Lockit_State != 2) {
        return self;
    }
    WIN32(EnterCriticalSection, ADDR(Lockit_CritSec));
    return self;
}

/* at exit: deletes the global critical section if it was fully created */
GAME_FN(0x5c1eab, CDECLCALL, void, CritSec_DeleteAtExit, (void)) {
    if (WIN32(InterlockedExchange, ADDR(Lockit_State), 3) == 2) {
        WIN32(DeleteCriticalSection, ADDR(Lockit_CritSec));
    }
}

/* releases the global critical section, if it was fully created */
GAME_FN(0x5c1ec9, CDECLCALL, void, CritSec_Leave, (void)) {
    if (Lockit_State == 2) {
        WIN32(LeaveCriticalSection, ADDR(Lockit_CritSec));
    }
}
