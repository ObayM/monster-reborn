#include "../decomp.h"

/* updates the selected record/time fields on self and invokes the final callback */
GAME_FN(0x43d670, THISCALL, uint32_t, sub_43d670, (uint8_t *self, uint32_t arg)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t word = (uint32_t)FIELD(uint16_t, self, 0x24);
    uint64_t ret64;
    uint32_t active;

    (void)arg;

    ret64 = CALL_CDECL64(0x45c280, word & 1u, (word >> 1) & 0x1fu, 0u);
    FIELD(uint32_t, frame, 0x0c) = (uint32_t)ret64;
    active = FIELD(uint32_t, self, 0xb8);
    FIELD(uint32_t, frame, 0x10) = (uint32_t)(ret64 >> 32);

    if (active == 0) {
        return 0;
    }

    uint32_t inv_global = (~(uint32_t)GAME_VAR(uint8_t, 0xa54e5c)) & 1u;
    uint32_t inv_word = (~word) & 1u;
    uint32_t selector_bit = inv_global ^ inv_word;
    uint32_t index = 3u + selector_bit * 2u;
    uint32_t inc = 0;

    if (FIELD(uint32_t, self, 0x18) == 1u) {
        int32_t x = FIELD(int32_t, self, 0x1c);
        if (x < 0x80) {
            if (((x / 16) & 1) != 0) {
                inc = 1;
            }
        }
    }
    if (inc == 0) {
        if ((GAME_VAR(uint32_t, 0x5f2fdc) == (uint32_t)(uintptr_t)self) &&
            (GAME_VAR(uint8_t, 0x5f2fe0) != 0)) {
            inc = 1;
        }
    }
    if (inc != 0) {
        index++;
    }

    FIELD(uint32_t, frame, 0x04) = index;

    uint8_t *mgr1 = (uint8_t *)(uintptr_t)GAME_VAR(uint32_t, 0x5f3024);
    uint32_t list1 = FIELD(uint32_t, mgr1, 0x08);
    int32_t value = FIELD(int32_t, (uint8_t *)(uintptr_t)list1, index * 8u + 4u);
    int32_t quotient = value / 1000;
    int32_t remainder = value % 1000;

    uint8_t *obj1 = (uint8_t *)(uintptr_t)FIELD(uint32_t, mgr1, 0x50);
    FIELD(uint32_t, frame, 0x08) = (uint32_t)remainder;
    uint32_t obj1_vtbl = FIELD(uint32_t, obj1, 0x00);
    uint32_t obj1_method = FIELD(uint32_t, (uint8_t *)(uintptr_t)obj1_vtbl, 0x00);
    CALL_THIS(obj1_method, (void *)obj1, (uint32_t)(uintptr_t)(frame + 4));

    uint32_t transformed_index1 = FIELD(uint32_t, frame, 0x04);
    uint32_t mgr1_vtbl = FIELD(uint32_t, mgr1, 0x00);
    uint32_t mgr1_method2 = FIELD(uint32_t, (uint8_t *)(uintptr_t)mgr1_vtbl, 0x08);
    CALL_THIS(mgr1_method2, (void *)mgr1, transformed_index1, 0xffffffffu);

    uint32_t arr1 = FIELD(uint32_t, mgr1, 0x28);
    uint32_t clear_index1 = FIELD(uint32_t, frame, 0x04);
    uint32_t arg_obj = FIELD(uint32_t, frame, 0x18);
    FIELD(uint32_t, (uint8_t *)(uintptr_t)arr1, clear_index1 * 4u) = 0u;

    uint32_t high_minus = FIELD(uint32_t, frame, 0x10) - FIELD(uint32_t, frame, 0x08);
    uint32_t low_minus = FIELD(uint32_t, frame, 0x0c) - (uint32_t)quotient;
    uint8_t *arg_obj_ptr = (uint8_t *)(uintptr_t)arg_obj;
    uint32_t arg_obj_vtbl = FIELD(uint32_t, arg_obj_ptr, 0x00);
    uint32_t list60_1 = FIELD(uint32_t, mgr1, 0x60);
    uint32_t rec1_index = FIELD(uint32_t, frame, 0x04);
    uint32_t record1 = FIELD(uint32_t, (uint8_t *)(uintptr_t)list60_1, rec1_index * 8u + 4u);
    uint32_t arg_obj_method = FIELD(uint32_t, (uint8_t *)(uintptr_t)arg_obj_vtbl, 0x4c);

    CALL_THIS(arg_obj_method, (void *)arg_obj_ptr,
              record1, low_minus, high_minus, 0u, 0u, 0u);

    uint8_t *mgr2 = (uint8_t *)(uintptr_t)GAME_VAR(uint32_t, 0x5f33ec);
    FIELD(uint32_t, frame, 0x18) = 0u;

    uint32_t obj2_num = FIELD(uint32_t, mgr2, 0x50);
    uint8_t *obj2 = (uint8_t *)(uintptr_t)obj2_num;
    uint32_t obj2_vtbl = FIELD(uint32_t, obj2, 0x00);
    uint32_t obj2_method = FIELD(uint32_t, (uint8_t *)(uintptr_t)obj2_vtbl, 0x00);
    CALL_THIS(obj2_method, (void *)obj2, (uint32_t)(uintptr_t)(frame + 0x18));

    uint32_t transformed_index2 = FIELD(uint32_t, frame, 0x18);
    uint32_t mgr2_vtbl = FIELD(uint32_t, mgr2, 0x00);
    uint32_t mgr2_method2 = FIELD(uint32_t, (uint8_t *)(uintptr_t)mgr2_vtbl, 0x08);
    CALL_THIS(mgr2_method2, (void *)mgr2, transformed_index2, 0xffffffffu);

    uint32_t arr2 = FIELD(uint32_t, mgr2, 0x28);
    uint32_t clear_index2 = FIELD(uint32_t, frame, 0x18);
    FIELD(uint32_t, (uint8_t *)(uintptr_t)arr2, clear_index2 * 4u) = 0u;

    uint32_t list60_2 = FIELD(uint32_t, mgr2, 0x60);
    uint32_t rec2_index = FIELD(uint32_t, frame, 0x18);
    uint32_t record2 = FIELD(uint32_t, (uint8_t *)(uintptr_t)list60_2, rec2_index * 8u + 4u);
    FIELD(uint32_t, self, 0xb0) = record2;

    uint8_t *mgr2_after = (uint8_t *)(uintptr_t)GAME_VAR(uint32_t, 0x5f33ec);
    uint32_t list_after = FIELD(uint32_t, mgr2_after, 0x08);
    uint32_t id_value = FIELD(uint32_t, (uint8_t *)(uintptr_t)list_after, 0x04);
    FIELD(uint32_t, self, 0xb4) = id_value;
    if (id_value == 0u) {
        id_value = 10u;
    }
    FIELD(uint32_t, self, 0xb4) = id_value;

    uint32_t low_final = FIELD(uint32_t, frame, 0x0c);
    uint32_t high_final = FIELD(uint32_t, frame, 0x10);
    uint32_t active_final = FIELD(uint32_t, self, 0xb8);
    uint32_t high_minus_one = high_final - 1u;

    return CALL_THIS(0x480690, (void *)(self + 0xac),
                     arg_obj, low_final, high_minus_one,
                     active_final, 0u, 7u);
}
