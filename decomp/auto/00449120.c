#include "../decomp.h"

static uint32_t rd32_449120(uint32_t addr) {
    return *(volatile uint32_t *)(uintptr_t)addr;
}

static void wr32_449120(uint32_t addr, uint32_t value) {
    *(volatile uint32_t *)(uintptr_t)addr = value;
}

static int32_t sar32_449120(int32_t value, unsigned count) {
    uint32_t u = (uint32_t)value;
    if (count == 0) return value;
    uint32_t r = u >> count;
    if (value < 0) r |= 0xffffffffu << (32u - count);
    return (int32_t)r;
}

/* updates an effect slot and spawns linked objects through several virtual methods */
GAME_FN(0x449120, THISCALL, void, TerrainFade_Draw, (uint8_t *self, uint8_t *arg)) {
    uint32_t selfAddr = (uint32_t)(uintptr_t)self;
    uint32_t frame = (uint32_t)(uintptr_t)guest_frame();
    int32_t v = (int32_t)rd32_449120(selfAddr + 0x10);

    if (v < 0x40) return;
    if (v < 0x180) return;
    if (v >= 0x280) return;

    uint32_t value14 = rd32_449120(selfAddr + 0x14);
    if (value14 == 0) {
        wr32_449120(selfAddr + 0x10, 0x280);
        return;
    }

    v -= 0x180;
    if (v >= 0x40) {
        if (v <= 0xc0) v = 0x40;
        else v -= 0x80;
    }

    uint32_t obj = rd32_449120(selfAddr + 0x18);
    uint32_t id = value14 + value14 + 1u;
    wr32_449120(frame + 0x10, id);

    uint32_t controller = rd32_449120(obj + 0x50);
    uint32_t fn = rd32_449120(rd32_449120(controller));
    CALL_THIS(fn, (void *)(uintptr_t)controller, (void *)(uintptr_t)(frame + 0x10));

    id = rd32_449120(frame + 0x10);
    fn = rd32_449120(rd32_449120(obj) + 8u);
    CALL_THIS(fn, (void *)(uintptr_t)obj, id, 0xffffffffu);

    uint32_t array = rd32_449120(obj + 0x28);
    id = rd32_449120(frame + 0x10);
    wr32_449120(array + id * 4u, 0);

    uint32_t list = rd32_449120(obj + 0x60);
    uint32_t elem = rd32_449120(list + id * 8u + 4u);
    fn = rd32_449120(rd32_449120(elem) + 0x38u);
    CALL_THIS(fn, (void *)(uintptr_t)elem,
              (void *)(uintptr_t)(frame + 0x18),
              (void *)(uintptr_t)(frame + 0x14));

    uint32_t coordBase = GAME_VAR(uint32_t, 0x5db570);

    uint32_t twoV = (uint32_t)v * 2u;
    uint32_t idxA = twoV & 0x1ffu;
    uint32_t idxB = (twoV - 0x80u) & 0x1ffu;

    uint32_t tableA = rd32_449120(ADDR(Math_Cosines) + idxA * 4u);
    uint32_t shifted = (0u - tableA) << 6;
    int32_t middle = sar32_449120((int32_t)shifted, 16u);
    int32_t adjusted = (int32_t)((uint32_t)middle + 0x80u);
    uint32_t prodA = (uint32_t)adjusted * rd32_449120(frame + 0x18);
    int32_t local1c = (int32_t)prodA / 128;
    wr32_449120(frame + 0x1c, (uint32_t)local1c);

    int32_t tableB = (int32_t)rd32_449120(ADDR(Math_Cosines) + idxB * 4u);
    uint32_t prodB = (uint32_t)tableB * rd32_449120(frame + 0x14);
    int32_t ebp = sar32_449120(tableB, 8u);
    int32_t local20 = sar32_449120((int32_t)prodB, 16u);
    wr32_449120(frame + 0x20, (uint32_t)local20);

    if (ebp >= 0x100) {
        uint32_t branch14 = rd32_449120(selfAddr + 0x14);
        uint32_t branchObj = rd32_449120(selfAddr + 0x18);
        uint32_t branchController = rd32_449120(branchObj + 0x50);
        uint32_t branchId = branch14 + branch14 + 1u;
        wr32_449120(frame + 0x10, branchId);

        fn = rd32_449120(rd32_449120(branchController));
        CALL_THIS(fn, (void *)(uintptr_t)branchController,
                  (void *)(uintptr_t)(frame + 0x10));

        branchId = rd32_449120(frame + 0x10);
        fn = rd32_449120(rd32_449120(branchObj) + 8u);
        CALL_THIS(fn, (void *)(uintptr_t)branchObj, branchId, 0xffffffffu);

        uint32_t branchArray = rd32_449120(branchObj + 0x28);
        branchId = rd32_449120(frame + 0x10);
        wr32_449120(branchArray + branchId * 4u, 0);

        int32_t c14 = (int32_t)rd32_449120(frame + 0x14);
        uint32_t cx = 0x12cu - (uint32_t)(c14 / 2);
        int32_t c18 = (int32_t)rd32_449120(frame + 0x18);
        uint32_t cy = coordBase - (uint32_t)(c18 / 2);

        uint32_t branchList = rd32_449120(branchObj + 0x60);
        branchId = rd32_449120(frame + 0x10);
        uint32_t target = rd32_449120(branchList + branchId * 8u + 4u);

        uint32_t argAddr = (uint32_t)(uintptr_t)arg;
        uint32_t argFn = rd32_449120(rd32_449120(argAddr) + 0x4cu);
        CALL_THIS(argFn, arg, target, cy, cx, 0u, 0u, 0u);
        return;
    }

    if (ebp == 0) return;

    {
        uint32_t branch14 = rd32_449120(selfAddr + 0x14);
        uint32_t branchObj = rd32_449120(selfAddr + 0x18);
        uint32_t branchController = rd32_449120(branchObj + 0x50);
        uint32_t branchId = branch14 + branch14 + 1u;
        wr32_449120(frame + 0x10, branchId);

        fn = rd32_449120(rd32_449120(branchController));
        CALL_THIS(fn, (void *)(uintptr_t)branchController,
                  (void *)(uintptr_t)(frame + 0x10));

        branchId = rd32_449120(frame + 0x10);
        fn = rd32_449120(rd32_449120(branchObj) + 8u);
        CALL_THIS(fn, (void *)(uintptr_t)branchObj, branchId, 0xffffffffu);

        uint32_t branchArray = rd32_449120(branchObj + 0x28);
        branchId = rd32_449120(frame + 0x10);
        wr32_449120(branchArray + branchId * 4u, 0);

        int32_t c20 = (int32_t)rd32_449120(frame + 0x20);
        uint32_t cx = 0x12cu - (uint32_t)(c20 / 2);
        int32_t c1c = (int32_t)rd32_449120(frame + 0x1c);
        uint32_t cy = coordBase - (uint32_t)(c1c / 2);

        uint32_t branchList = rd32_449120(branchObj + 0x60);
        branchId = rd32_449120(frame + 0x10);
        uint32_t target = rd32_449120(branchList + branchId * 8u + 4u);

        uint32_t argAddr = (uint32_t)(uintptr_t)arg;
        uint32_t argFn = rd32_449120(rd32_449120(argAddr) + 0x18u);
        CALL_THIS(argFn, arg, target, cy, cx, (uint32_t)ebp, 0u,
                  (void *)(uintptr_t)(frame + 0x1c), 0u);
    }
}
