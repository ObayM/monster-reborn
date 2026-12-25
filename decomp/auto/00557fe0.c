#include "../decomp.h"

static uint32_t VTableFn(uint32_t obj, uint32_t off) {
    return *(uint32_t *)(*(uint32_t *)obj + off);
}

/* dispatches a clipped transfer between two objects through their virtual methods */
GAME_FN(0x557fe0, CDECLCALL, uint32_t, Wipe_SmearColumnsRun, (uint32_t arg1, uint32_t arg2, uint32_t arg3,
                                                   uint32_t arg4, int32_t arg5, uint32_t arg6,
                                                   uint32_t arg7, uint32_t arg8, uint32_t arg9))
{
    if (arg5 <= 0) {
        return 0;
    }

    if (arg5 >= 0x100) {
        if (arg7 <= 3) {
            switch (arg7) {
            case 0:
                return CALL_THIS(VTableFn(arg2, 0x0c), arg2, arg1, arg3, arg4, 0u, 0u, arg9);
            case 1:
                return CALL_THIS(VTableFn(arg2, 0x08), arg2, arg1, arg3, arg4, 0u, 0u, arg9);
            case 2:
                return CALL_THIS(VTableFn(arg2, 0x20), arg2, arg1, arg3, arg4, arg8, 0u, 0u, arg9);
            case 3:
                return CALL_THIS(VTableFn(arg2, 0x4c), arg2, arg1, arg3, arg4, 0u, 0u, arg9);
            }
        }
    }

    {
        uint8_t *gf = (uint8_t *)guest_frame();
        int32_t count = arg5;
        uint32_t edi_arg1 = *(volatile uint32_t *)(gf + 0x28);

        CALL_THIS(VTableFn(edi_arg1, 0x38), edi_arg1,
                  (uint32_t)(gf + 0x28), (uint32_t)(gf + 0x38));

        uint32_t esi_arg2 = *(volatile uint32_t *)(gf + 0x2c);
        CALL_THIS(VTableFn(esi_arg2, 0x38), esi_arg2,
                  (uint32_t)(gf + 0x04), (uint32_t)(gf + 0x08));

        uint32_t updated_arg5 = *(volatile uint32_t *)(gf + 0x38);
        uint32_t updated_arg1 = *(volatile uint32_t *)(gf + 0x28);

        *(volatile uint32_t *)(gf + 0x10) = updated_arg5;
        *(volatile uint32_t *)(gf + 0x20) = updated_arg5;
        *(volatile uint32_t *)(gf + 0x18) = 0;

        int32_t prod = (int32_t)((uint32_t)updated_arg1 * (uint32_t)count);
        int32_t E = prod / 256;

        uint32_t l14_val;
        if (*(volatile uint8_t *)(gf + 0x3c) != 0) {
            *(volatile uint32_t *)(gf + 0x1c) = updated_arg1;
            l14_val = updated_arg1 - (uint32_t)E;
            *(volatile uint32_t *)(gf + 0x14) = l14_val;
        } else {
            *(volatile uint32_t *)(gf + 0x1c) = (uint32_t)E;
            l14_val = 0;
            *(volatile uint32_t *)(gf + 0x14) = 0;
        }

        uint32_t l1c_val = *(volatile uint32_t *)(gf + 0x1c);
        uint32_t ebx_arg9 = *(volatile uint32_t *)(gf + 0x48);
        uint32_t ebp_arg3 = *(volatile uint32_t *)(gf + 0x30);

        if (l14_val != l1c_val) {
            uint32_t arg7_now = *(volatile uint32_t *)(gf + 0x40);
            if (arg7_now <= 3) {
                uint32_t arg4_now = *(volatile uint32_t *)(gf + 0x34);
                uint32_t sum = l14_val + ebp_arg3;
                switch (arg7_now) {
                case 0:
                    CALL_THIS(VTableFn(esi_arg2, 0x0c), esi_arg2,
                              edi_arg1, sum, arg4_now,
                              (uint32_t)(gf + 0x14), 0u, ebx_arg9);
                    break;
                case 1:
                    CALL_THIS(VTableFn(esi_arg2, 0x08), esi_arg2,
                              edi_arg1, sum, arg4_now,
                              (uint32_t)(gf + 0x14), 0u, ebx_arg9);
                    break;
                case 2: {
                    uint32_t arg8_now = *(volatile uint32_t *)(gf + 0x44);
                    CALL_THIS(VTableFn(esi_arg2, 0x20), esi_arg2,
                              edi_arg1, sum, arg4_now, arg8_now,
                              (uint32_t)(gf + 0x14), 0u, ebx_arg9);
                    break;
                }
                case 3:
                    CALL_THIS(VTableFn(esi_arg2, 0x4c), esi_arg2,
                              edi_arg1, sum, arg4_now,
                              (uint32_t)(gf + 0x14), 0u, ebx_arg9);
                    break;
                }
            }
        }

        uint32_t ecx_after = *(volatile uint32_t *)(gf + 0x14);
        uint32_t outv;
        uint32_t slotval;
        uint32_t testv;

        if (*(volatile uint8_t *)(gf + 0x3c) != 0) {
            uint32_t x0 = ecx_after;
            outv = 0;
            *(volatile uint32_t *)(gf + 0x1c) = x0;
            slotval = x0 + ebp_arg3;
            testv = x0 - 1;
            *(volatile uint32_t *)(gf + 0x14) = testv;
        } else {
            uint32_t t = *(volatile uint32_t *)(gf + 0x1c);
            outv = t + ebp_arg3;
            *(volatile uint32_t *)(gf + 0x1c) = t + 1;
            uint32_t c_val = *(volatile uint32_t *)(gf + 0x04);
            uint32_t eax_temp = c_val - t;
            *(volatile uint32_t *)(gf + 0x14) = t;
            eax_temp -= ebp_arg3;
            slotval = eax_temp;
            testv = t;
        }

        *(volatile uint32_t *)(gf + 0x0c) = slotval;
        if ((int32_t)testv < 0) {
            *(volatile uint32_t *)(gf + 0x14) = 0;
        }

        {
            uint32_t clamp_arg1 = *(volatile uint32_t *)(gf + 0x28);
            uint32_t l1c_now = *(volatile uint32_t *)(gf + 0x1c);
            if ((int32_t)l1c_now > (int32_t)clamp_arg1) {
                *(volatile uint32_t *)(gf + 0x1c) = clamp_arg1;
            }
        }

        {
            uint32_t arg7_final = *(volatile uint32_t *)(gf + 0x40);
            if (arg7_final <= 3) {
                uint32_t arg4_final = *(volatile uint32_t *)(gf + 0x34);
                switch (arg7_final) {
                case 0:
                    CALL_THIS(VTableFn(esi_arg2, 0x0c), esi_arg2,
                              edi_arg1, outv, arg4_final,
                              (uint32_t)(gf + 0x14), (uint32_t)(gf + 0x0c), ebx_arg9);
                    break;
                case 1:
                    CALL_THIS(VTableFn(esi_arg2, 0x08), esi_arg2,
                              edi_arg1, outv, arg4_final,
                              (uint32_t)(gf + 0x14), (uint32_t)(gf + 0x0c), ebx_arg9);
                    break;
                case 2: {
                    uint32_t arg8_final = *(volatile uint32_t *)(gf + 0x44);
                    CALL_THIS(VTableFn(esi_arg2, 0x20), esi_arg2,
                              edi_arg1, outv, arg4_final, arg8_final,
                              (uint32_t)(gf + 0x14), (uint32_t)(gf + 0x0c), ebx_arg9);
                    break;
                }
                case 3:
                    CALL_THIS(VTableFn(esi_arg2, 0x4c), esi_arg2,
                              edi_arg1, outv, arg4_final,
                              (uint32_t)(gf + 0x14), (uint32_t)(gf + 0x0c), ebx_arg9);
                    break;
                }
            }
        }
    }

    return 0;
}
