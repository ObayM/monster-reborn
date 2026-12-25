#include "../decomp.h"

/* scales the argument, divides by a field, and invokes an interface method; returns whether its HRESULT is nonnegative */
GAME_FN(0x491f10, THISCALL, uint32_t, DShowReader_Seek, (uint8_t *self, uint32_t value)) {
    uint32_t base = (uint32_t)(uintptr_t)self - *(uint32_t *)(uintptr_t)(self - 4);
    uint32_t obj = *(uint32_t *)(uintptr_t)(base - 0x20);
    uint32_t vtable = *(uint32_t *)(uintptr_t)obj;
    uint64_t product = (uint64_t)value * 0x989680ULL;
    uint32_t denom = *(uint32_t *)(uintptr_t)(base - 0x30);
    uint64_t quotient = product / (uint64_t)denom;
    uint32_t method = *(uint32_t *)(uintptr_t)(vtable + 0x28);
    uint32_t res = CALL_STD(method, obj, (uint32_t)quotient, (uint32_t)(quotient >> 32));
    return (res & 0xFFFFFF00u) | (uint32_t)((int32_t)res >= 0);
}
