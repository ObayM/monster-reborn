#include "../decomp.h"

/* Releases a COM-style interface pointer stored at offset 4 and nulls it. */
typedef struct InterfaceHolder InterfaceHolder;
struct InterfaceHolder {
    uint32_t vtbl;        /* 0x00 */
    void* iface;          /* 0x04 */
};
_Static_assert(offsetof(InterfaceHolder, iface) == 4, "InterfaceHolder");

GAME_FN(0x4a62c0, THISCALL, void, ReleaseInterface_4a62c0, (InterfaceHolder* self)) {
    void* iface = self->iface;
    if (iface) {
        void** vtbl = *(void***)iface;
        CALL_STD((uint32_t)vtbl[2], iface);
        self->iface = NULL;
    }
}
