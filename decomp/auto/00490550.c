#include "../decomp.h"

/* constructs a 0x70-byte object with virtual bases (allocated via Mem_Alloc), initializes a shared singleton at DirectSound_Object on first use, returns the adjusted virtual-base pointer */
GAME_FN(0x490550, CDECLCALL, uint32_t, Music_Create, (void)) {
    volatile uint32_t stack_pad = 0;
    uint8_t junk = 0;
    uint32_t esi = CALL(Mem_Alloc, 0x70);
    if (esi == 0) {
        return 0;
    }
    uint32_t edi;
    uint32_t ecx, eax, edx;

    FIELD(uint32_t, esi, 0x10) = ADDR(Music_Vbtable);
    FIELD(uint32_t, esi, 0x6c) = ADDR(Music_BaseVtable);
    CALL(Thread_Init, esi);
    edi = esi + 0x20;
    FIELD(uint32_t, edi, 0x4) = 0;
    FIELD(uint32_t, edi, 0) = ADDR(AudioFactoryRef_Vtable);
    FIELD(uint32_t, edi, 0xc) = 0;
    FIELD(uint32_t, edi, 0x8) = 0;
    FIELD(uint8_t, esi, 0x34) = junk;
    CALL(String_Tidy, esi + 0x34, 0);
    ecx = FIELD(uint32_t, esi, 0x10);
    FIELD(uint32_t, esi, 0) = ADDR(Music_ThreadVtable);
    edx = FIELD(uint32_t, ecx, 0x4);
    FIELD(uint32_t, edx + esi, 0x10) = ADDR(Music_Vtable);
    eax = FIELD(uint32_t, FIELD(uint32_t, esi, 0x10), 0x4);
    FIELD(uint32_t, eax + esi, 0xc) = eax - 0x5c;

    eax = DirectSound_Users;
    DirectSound_Users = eax + 1;
    if (eax == 0) {
        if (DirectSound_Owned == 0) {
            DirectSound_Owned = 0;
            DirectSound_Object = 0;
        } else {
            uint32_t p = CALL(OwnedPtr_Detach, ADDR(DirectSound_Owned));
            if (p != 0) {
                uint32_t vt = FIELD(uint32_t, p, 0);
                CALL_THIS(FIELD(uint32_t, vt, 4), p, 1);
            }
        }
        eax = CALL(Mem_Alloc, 0x18);
        if (eax != 0) {
            eax = CALL(DirectSound_Construct, eax);
        } else {
            eax = 0;
        }
        DirectSound_Object = eax;
        DirectSound_Owned = 1;
    }
    (void)stack_pad;
    eax = DirectSound_Object;
    FIELD(uint8_t, esi, 0x16) = 0;
    FIELD(uint32_t, esi, 0x48) = eax;
    FIELD(uint8_t, esi, 0x15) = 1;
    FIELD(uint32_t, esi, 0x54) = 0;
    FIELD(uint32_t, esi, 0x50) = 0;
    FIELD(uint32_t, esi, 0x58) = 0;
    FIELD(uint32_t, esi, 0x4c) = 4;
    FIELD(uint32_t, esi, 0x30) = 0;
    FIELD(uint32_t, esi, 0x5c) = 0;
    FIELD(uint8_t, esi, 0x17) = 0;
    FIELD(uint32_t, esi, 0x64) = 0xfffffffe;
    FIELD(uint32_t, esi, 0x18) = 0;
    edx = FIELD(uint32_t, edi, 0);
    CALL_THIS(FIELD(uint32_t, edx, 4), edi);
    eax = CALL(Mem_Alloc, 4);
    if (eax != 0) {
        FIELD(uint32_t, eax, 0) = ADDR(AudioReaderFactory_Vtable);
    } else {
        eax = 0;
    }
    FIELD(uint32_t, edi, 0x4) = eax;
    FIELD(uint32_t, edi, 0xc) = edi;
    FIELD(uint32_t, edi, 0x8) = edi;
    FIELD(uint32_t, esi, 0x1c) = 0;
    FIELD(uint32_t, esi, 0x44) = 0;
    eax = FIELD(uint32_t, esi, 0x10);
    ecx = FIELD(uint32_t, eax, 0x4);
    return ecx + esi + 0x10;
}
