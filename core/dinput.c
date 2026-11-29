/* DirectInput (v3-style IDirectInputA): system keyboard and mouse, polled via GetDeviceState. */
#define _GNU_SOURCE
#include "win.h"

extern BYTE g_keystate[256];
#define DIERR_DEVICENOTREG ((HRESULT)0x80040154)

/* Windows virtual-key code -> DirectInput scan code (DIK_*) */
static const BYTE vk_to_dik[256] = {
    [0x1b]=0x01, ['1']=0x02, ['2']=0x03, ['3']=0x04, ['4']=0x05, ['5']=0x06, ['6']=0x07, ['7']=0x08, ['8']=0x09, ['9']=0x0a, ['0']=0x0b,
    [0xbd]=0x0c, [0xbb]=0x0d, [0x08]=0x0e, [0x09]=0x0f,
    ['Q']=0x10, ['W']=0x11, ['E']=0x12, ['R']=0x13, ['T']=0x14, ['Y']=0x15, ['U']=0x16, ['I']=0x17, ['O']=0x18, ['P']=0x19,
    [0xdb]=0x1a, [0xdd]=0x1b, [0x0d]=0x1c, [0x11]=0x1d, [0xa2]=0x1d,
    ['A']=0x1e, ['S']=0x1f, ['D']=0x20, ['F']=0x21, ['G']=0x22, ['H']=0x23, ['J']=0x24, ['K']=0x25, ['L']=0x26,
    [0xba]=0x27, [0xde]=0x28, [0xc0]=0x29, [0x10]=0x2a, [0xa0]=0x2a, [0xdc]=0x2b,
    ['Z']=0x2c, ['X']=0x2d, ['C']=0x2e, ['V']=0x2f, ['B']=0x30, ['N']=0x31, ['M']=0x32, [0xbc]=0x33, [0xbe]=0x34, [0xbf]=0x35,
    [0xa1]=0x36, [0x6a]=0x37, [0x12]=0x38, [0xa4]=0x38, [0x20]=0x39, [0x14]=0x3a,
    [0x70]=0x3b, [0x71]=0x3c, [0x72]=0x3d, [0x73]=0x3e, [0x74]=0x3f, [0x75]=0x40, [0x76]=0x41, [0x77]=0x42, [0x78]=0x43, [0x79]=0x44,
    [0x90]=0x45, [0x91]=0x46, [0x67]=0x47, [0x68]=0x48, [0x69]=0x49, [0x6d]=0x4a, [0x64]=0x4b, [0x65]=0x4c, [0x66]=0x4d, [0x6b]=0x4e,
    [0x61]=0x4f, [0x62]=0x50, [0x63]=0x51, [0x60]=0x52, [0x6e]=0x53, [0x7a]=0x57, [0x7b]=0x58,
    [0xa3]=0x9d, [0x6f]=0xb5, [0xa5]=0xb8, [0x24]=0xc7, [0x26]=0xc8, [0x21]=0xc9, [0x25]=0xcb, [0x27]=0xcd, [0x23]=0xcf,
    [0x28]=0xd0, [0x22]=0xd1, [0x2d]=0xd2, [0x2e]=0xd3,
};

struct didev { void **vtbl; LONG ref; int kind; /* 0 keyboard, 1 mouse */ int acquired; POINT last; };
struct diobj { void **vtbl; LONG ref; };

#define DEV_UNIMPL(n) static HRESULT WINAPI dev_unimpl_##n(void *t) { yfatal("IDirectInputDevice method #%d not implemented", n); }
DEV_UNIMPL(4) DEV_UNIMPL(10) DEV_UNIMPL(14) DEV_UNIMPL(15) DEV_UNIMPL(16)

static HRESULT WINAPI dev_QI(struct didev *d, const GUID *iid, void **out) { d->ref++; *out = d; return S_OK; }
static ULONG WINAPI dev_AddRef(struct didev *d) { return ++d->ref; }
static ULONG WINAPI dev_Release(struct didev *d) { LONG r = --d->ref; if (r <= 0) { free(d); return 0; } return r; }
static HRESULT WINAPI dev_GetCapabilities(struct didev *d, DWORD *caps) { DWORD sz = caps[0]; memset(caps, 0, sz); caps[0] = sz; caps[1] = 1 | 2; caps[2] = d->kind ? 0x112 : 0x413; caps[3] = d->kind ? 3 : 0; caps[4] = d->kind ? 3 : 256; return S_OK; }
static HRESULT WINAPI dev_GetProperty(struct didev *d, void *guid, void *hdr) { return E_NOTIMPL; }
static HRESULT WINAPI dev_SetProperty(struct didev *d, void *guid, void *hdr) { return S_OK; }
static HRESULT WINAPI dev_Acquire(struct didev *d) { d->acquired = 1; return S_OK; }
static HRESULT WINAPI dev_Unacquire(struct didev *d) { d->acquired = 0; return S_OK; }
BOOL user32_get_cursor(POINT *p);
static HRESULT WINAPI dev_GetDeviceState(struct didev *d, DWORD cb, BYTE *data) {
    memset(data, 0, cb);
    if (d->kind == 0) {
        for (int vk = 0; vk < 256; vk++) if ((g_keystate[vk] & 0x80) && vk_to_dik[vk] && vk_to_dik[vk] < cb) data[vk_to_dik[vk]] = 0x80;
    } else if (cb >= 16) {
        POINT p; user32_get_cursor(&p);
        LONG *m = (LONG *)data; m[0] = p.x - d->last.x; m[1] = p.y - d->last.y; d->last = p;
        data[12] = g_keystate[1]; data[13] = g_keystate[2]; data[14] = g_keystate[4];
    }
    return S_OK;
}
static HRESULT WINAPI dev_SetDataFormat(struct didev *d, void *fmt) { return S_OK; }
static HRESULT WINAPI dev_SetEventNotification(struct didev *d, HANDLE ev) { return S_OK; }
static HRESULT WINAPI dev_SetCooperativeLevel(struct didev *d, HWND h, DWORD flags) { return S_OK; }
static HRESULT WINAPI dev_Initialize(struct didev *d, HINSTANCE i, DWORD ver, void *guid) { return S_OK; }
static void *dev_vtbl[18] = {
    dev_QI, dev_AddRef, dev_Release, dev_GetCapabilities, dev_unimpl_4, dev_GetProperty, dev_SetProperty, dev_Acquire, dev_Unacquire,
    dev_GetDeviceState, dev_unimpl_10, dev_SetDataFormat, dev_SetEventNotification, dev_SetCooperativeLevel, dev_unimpl_14, dev_unimpl_15,
    dev_unimpl_16, dev_Initialize,
};

static HRESULT WINAPI di_QI(struct diobj *d, const GUID *iid, void **out) { d->ref++; *out = d; return S_OK; }
static ULONG WINAPI di_AddRef(struct diobj *d) { return ++d->ref; }
static ULONG WINAPI di_Release(struct diobj *d) { LONG r = --d->ref; if (r <= 0) { free(d); return 0; } return r; }
static HRESULT WINAPI di_CreateDevice(struct diobj *d, const GUID *g, struct didev **out, void *outer) {
    *out = NULL;
    int kind;
    if (g->Data1 == 0x6F1D2B61) kind = 0; else if (g->Data1 == 0x6F1D2B60) kind = 1;
    else { ylog("DirectInput: device {%08x-...} not present (no joystick)", g->Data1); return DIERR_DEVICENOTREG; }
    struct didev *dev = calloc(1, sizeof *dev); dev->vtbl = dev_vtbl; dev->ref = 1; dev->kind = kind;
    ylog("DirectInput: created %s device", kind ? "mouse" : "keyboard");
    *out = dev; return S_OK;
}
static HRESULT WINAPI di_EnumDevices(struct diobj *d, DWORD type, void *cb, void *ref, DWORD flags) { return S_OK; }
static HRESULT WINAPI di_GetDeviceStatus(struct diobj *d, const GUID *g) { return (g->Data1 == 0x6F1D2B61 || g->Data1 == 0x6F1D2B60) ? S_OK : 1; }
static HRESULT WINAPI di_RunControlPanel(struct diobj *d, HWND h, DWORD f) { return S_OK; }
static HRESULT WINAPI di_Initialize(struct diobj *d, HINSTANCE i, DWORD ver) { return S_OK; }
static void *di_vtbl[8] = { di_QI, di_AddRef, di_Release, di_CreateDevice, di_EnumDevices, di_GetDeviceStatus, di_RunControlPanel, di_Initialize };

void *dinput_create(void) { struct diobj *d = calloc(1, sizeof *d); d->vtbl = di_vtbl; d->ref = 1; return d; }
WAPI("dinput.dll", HRESULT, DirectInputCreateA, (HINSTANCE inst, DWORD ver, void **out, void *outer)) { *out = dinput_create(); return S_OK; }
