#include "../decomp.h"

/* checks a virtual state flag and, when needed, synchronizes a value with a peer object if they differ by at most 100 */
GAME_FN(0x494cf0, THISCALL, uint32_t, sub_494cf0, (void *self)) {
    uint32_t *vtbl = FIELD(uint32_t *, self, 0);
    uint32_t r1 = CALL_THIS(vtbl[8], self);
    uint32_t flag = (uint32_t)FIELD(uint8_t, self, 0x34);

    if ((r1 & 0xffu) != 0) {
        return (r1 & 0xffffff00u) | flag;
    }
    if (flag == 0) {
        return r1 & 0xffffff00u;
    }

    guest_shift(-4);   /* edi is only saved from here on */
    vtbl = FIELD(uint32_t *, self, 0);
    uint32_t iVar3 = CALL_THIS(vtbl[12], self);

    void *peer = (void *)FIELD(uint32_t, self, 8);
    uint32_t *peerVtbl = FIELD(uint32_t *, peer, 0);
    uint32_t iVar4 = CALL_THIS(peerVtbl[9], peer);

    int32_t diff = (int32_t)(iVar3 - iVar4);
    uint32_t last = iVar4;
    if (diff >= -100 && diff <= 100) {
        vtbl = FIELD(uint32_t *, self, 0);
        (void)CALL_THIS(vtbl[5], self);

        peer = (void *)FIELD(uint32_t, self, 8);
        peerVtbl = FIELD(uint32_t *, peer, 0);
        last = CALL_THIS(peerVtbl[15], peer, iVar3);
    }

    return (last & 0xffffff00u) | (uint32_t)FIELD(uint8_t, self, 0x34);
}
