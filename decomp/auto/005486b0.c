#include "../types/pad.h"

/* DIPROPDWORD-style parameter block handed to the device's GetProperty: the range comes back in the two out fields */
typedef struct LoadParams LoadParams;
struct LoadParams {
    uint32_t size;    /* 0x00 */
    uint32_t stride;  /* 0x04 */
    uint32_t mode;    /* 0x08 */
    uint32_t flags;   /* 0x0c */
    uint32_t out0;    /* 0x10 */
    uint32_t out1;    /* 0x14 */
};
_Static_assert(offsetof(LoadParams, size) == 0x00 &&
               offsetof(LoadParams, stride) == 0x04 &&
               offsetof(LoadParams, mode) == 0x08 &&
               offsetof(LoadParams, flags) == 0x0c &&
               offsetof(LoadParams, out0) == 0x10 &&
               offsetof(LoadParams, out1) == 0x14, "LoadParams");

static uint32_t VTableGet(uint32_t obj, uint32_t off) {
    return *(uint32_t *)(*(uint32_t *)(uintptr_t)obj + off);
}

/* opens the DirectInput device the pad is set to and reads its axis ranges */
GAME_FN(0x5486b0, THISCALL, uint32_t, DirectPad_Open, (DirectPad *pad)) {
    uint32_t device_out;
    LoadParams props;
    uint32_t i;

    CALL(DirectPad_Release, pad);
    pad->ready = 0;
    if (pad->device == PAD_DEVICE_NONE)
        return 2;

    pad->buttons.current = 0;
    for (i = 0; i < 0x80; i++)
        ((uint32_t *)pad->buttons.down)[i] = 0;

    if (Pad_DeviceCount == 0)
        return 2;

    device_out = 0;
    {
        uint32_t direct_input = *(uint32_t *)(DirectInput_Object + 8);
        uint32_t entry, result;

        if (direct_input == 0)
            return 2;

        entry = Pad_Devices + (pad->device - PAD_DEVICE_DIRECTINPUT) * 20u;
        if (FIELD(uint8_t, entry, 0x10) == 0) {
            pad->device = PAD_DEVICE_NONE;
            return 2;
        }

        result = CALL_THIS(VTableGet(direct_input, 0xc), direct_input, direct_input, entry, &device_out, 0);
        if ((int32_t)result < 0)
            return 2;
    }

    /* turn the created object into the interface we keep, then drop the original */
    {
        uint32_t created = device_out;
        uint32_t result = CALL_STD(VTableGet(created, 0), created, 0x5ddbf0, &pad->input);
        CALL_STD(VTableGet(created, 8), created);
        if ((int32_t)result < 0)
            return 2;
    }

    /* sizes first, then ask the device what it is and what it can do */
    {
        uint32_t device = pad->input;
        FIELD(uint32_t, pad->instance, 0x00) = 0x244;
        CALL_THIS(VTableGet(device, 0x3c), device, device, pad->instance);

        device = pad->input;
        FIELD(uint32_t, pad->caps, 0x00) = 0x2c;
        CALL_THIS(VTableGet(device, 0xc), device, device, pad->caps);
    }

    {
        uint32_t device = pad->input;
        if (CALL_STD(VTableGet(device, 0x2c), device, 0x5ddcb0) != 0) {
            uint32_t chk = pad->input;
            if (chk != 0) {
                CALL_STD(VTableGet(chk, 8), chk);
                pad->input = 0;
            }
            return 2;
        }
    }

    {
        uint32_t device = pad->input;
        uint32_t format_slot = VTableGet(device, 0x34);
        uint32_t window = CALL(WinApp_GetCurrentWindow, 6);
        uint32_t result = CALL_STD(format_slot, device, window, 6);
        if (result != 0) {
            uint32_t chk = pad->input;
            if (chk != 0) {
                CALL_STD(VTableGet(chk, 8), chk);
                pad->input = 0;
            }
        }
    }

    /* left/right axis range: keep the third of the range each side of centre */
    for (i = 0; i < 6; i++)
        ((uint32_t *)&props)[i] = 0;
    props.size = 0x18;
    props.stride = 0x10;
    props.mode = 0;
    props.flags = 1;
    {
        uint32_t device = pad->input;
        CALL_STD(VTableGet(device, 0x14), device, 4, &props);
    }
    {
        uint32_t low = props.out0;
        uint32_t high = props.out1;
        int32_t below = (int32_t)(high + low * 2u);
        int32_t above = (int32_t)(low + high * 2u);
        pad->left_below = (uint32_t)(below / 3);
        pad->right_above = (uint32_t)(above / 3);
    }

    /* up/down axis range the same way */
    for (i = 0; i < 6; i++)
        ((uint32_t *)&props)[i] = 0;
    props.size = 0x18;
    props.stride = 0x10;
    props.mode = 4;
    props.flags = 1;
    {
        uint32_t device = pad->input;
        CALL_STD(VTableGet(device, 0x14), device, 4, &props);
    }
    {
        uint32_t device = pad->input;
        uint32_t low = props.out0;
        uint32_t high = props.out1;
        int32_t below = (int32_t)(high + low * 2u);
        int32_t above = (int32_t)(low + high * 2u);
        pad->ready = 1;
        pad->up_below = (uint32_t)(below / 3);
        pad->has_state = 0;
        pad->down_above = (uint32_t)(above / 3);
        if (CALL_STD(VTableGet(device, 0x1c), device) != 0)
            pad->has_state = 0;
        else
            pad->has_state = 1;
    }
    return 0;
}
