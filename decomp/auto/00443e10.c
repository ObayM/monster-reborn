#include "../decomp.h"

/* sets the object's vtable pointer */
GAME_FN(0x443e10, THISCALL, void, Packet_ConstructBase, (uint32_t *self)) {
    *self = ADDR(PacketBase_Vtable);
}
