/* advapi32 (registry), winmm (timers/joystick), ole32/oleaut32 (COM entry points), msacm32. */
#define _GNU_SOURCE
#include "win.h"
#include <pthread.h>
#include <unistd.h>

/* ======================= registry (persisted to registry.txt in the game dir) ======================= */
struct regval { char key[200]; char name[64]; DWORD type; DWORD size; BYTE *data; };
static struct regval g_reg[256]; static int g_nreg, g_reg_loaded;
static char *g_keys[64]; static int g_nkeys;
#define HKEY_OF(i) ((HKEY)(uintptr_t)(0x50000000 + (i)))
static const char *key_path(HKEY h) {
    uintptr_t v = (uintptr_t)h;
    if (v >= 0x50000000 && v < 0x50000000 + (uintptr_t)g_nkeys) return g_keys[v - 0x50000000];
    if (v == 0x80000001) return "HKCU"; if (v == 0x80000002) return "HKLM"; if (v == 0x80000000) return "HKCR";
    return "?";
}
static void reg_path(char *out, size_t n) { snprintf(out, n, "%s/registry.txt", g_game_dir); }
static void reg_load(void) {
    if (g_reg_loaded) return; g_reg_loaded = 1;
    char p[1100]; reg_path(p, sizeof p);
    FILE *f = fopen(p, "r"); if (!f) return;
    char line[8192];
    while (fgets(line, sizeof line, f) && g_nreg < 256) {
        struct regval *v = &g_reg[g_nreg]; char *k = strtok(line, "\t"), *n = strtok(NULL, "\t"), *t = strtok(NULL, "\t"), *hex = strtok(NULL, "\t\n");
        if (!k || !n || !t) continue;
        strncpy(v->key, k, 199); strncpy(v->name, strcmp(n, "@") ? n : "", 63); v->type = atoi(t);
        v->size = hex ? strlen(hex) / 2 : 0; v->data = (malloc)(v->size + 1);
        for (DWORD i = 0; i < v->size; i++) { unsigned b; sscanf(hex + i * 2, "%2x", &b); v->data[i] = b; }
        g_nreg++;
    }
    fclose(f);
}
static void reg_save(void) {
    char p[1100]; reg_path(p, sizeof p);
    FILE *f = fopen(p, "w"); if (!f) return;
    for (int i = 0; i < g_nreg; i++) {
        fprintf(f, "%s\t%s\t%u\t", g_reg[i].key, g_reg[i].name[0] ? g_reg[i].name : "@", g_reg[i].type);
        for (DWORD j = 0; j < g_reg[i].size; j++) fprintf(f, "%02x", g_reg[i].data[j]);
        fputc('\n', f);
    }
    fclose(f);
}
WAPI("advapi32.dll", LONG, RegCreateKeyExA, (HKEY h, const char *sub, DWORD res, char *cls, DWORD opt, DWORD sam, void *sa, HKEY *out, DWORD *disp)) {
    reg_load();
    char full[256]; snprintf(full, sizeof full, "%s\\%s", key_path(h), sub ? sub : "");
    if (g_nkeys >= 64) return 8;
    g_keys[g_nkeys] = strdup(full); *out = HKEY_OF(g_nkeys++);
    if (disp) *disp = 2;
    TRACE("RegCreateKeyExA(%s)", full);
    return 0;
}
WAPI("advapi32.dll", LONG, RegCloseKey, (HKEY h)) { return 0; }
static struct regval *reg_find(HKEY h, const char *name) {
    const char *k = key_path(h); if (!name) name = "";
    for (int i = 0; i < g_nreg; i++) if (!strcasecmp(g_reg[i].key, k) && !strcasecmp(g_reg[i].name, name)) return &g_reg[i];
    return NULL;
}
WAPI("advapi32.dll", LONG, RegQueryValueExA, (HKEY h, const char *name, DWORD *res, DWORD *type, BYTE *data, DWORD *cb)) {
    reg_load();
    struct regval *v = reg_find(h, name);
    ylog("registry read %s\\%s -> %s", key_path(h), name ? name : "", v ? "found" : "missing");
    if (!v) return 2;
    if (type) *type = v->type;
    if (data && cb) { if (*cb < v->size) { *cb = v->size; return 234; } memcpy(data, v->data, v->size); }
    if (cb) *cb = v->size;
    return 0;
}
WAPI("advapi32.dll", LONG, RegSetValueExA, (HKEY h, const char *name, DWORD res, DWORD type, const BYTE *data, DWORD cb)) {
    reg_load();
    struct regval *v = reg_find(h, name);
    if (!v) { if (g_nreg >= 256) return 8; v = &g_reg[g_nreg++]; strncpy(v->key, key_path(h), 199); strncpy(v->name, name ? name : "", 63); }
    else (free)(v->data);
    v->type = type; v->size = cb; v->data = (malloc)(cb + 1); memcpy(v->data, data, cb);
    TRACE("registry write %s\\%s (%u bytes)", v->key, v->name, cb);
    reg_save();
    return 0;
}
WAPI("advapi32.dll", BOOL, GetUserNameA, (char *buf, DWORD *n)) { if (*n < 7) { *n = 7; return FALSE; } strcpy(buf, "Player"); *n = 7; return TRUE; }

/* ======================= winmm ======================= */
WAPI("winmm.dll", DWORD, timeGetTime, (void)) { if (g_det) det_time_query(); return now_ms(); }
WAPI("winmm.dll", UINT, timeBeginPeriod, (UINT p)) { return 0; }
WAPI("winmm.dll", UINT, timeEndPeriod, (UINT p)) { return 0; }
WAPI("winmm.dll", UINT, timeGetDevCaps, (UINT *tc, UINT cb)) { tc[0] = 1; tc[1] = 1000000; return 0; }
WAPI("winmm.dll", UINT, joyGetNumDevs, (void)) { return 0; }
WAPI("winmm.dll", UINT, joyGetPos, (UINT id, void *info)) { return 167; }
WAPI("winmm.dll", UINT, joyGetPosEx, (UINT id, void *info)) { return 167; }
WAPI("winmm.dll", UINT, joyGetDevCapsA, (UINT id, void *caps, UINT cb)) { return 165; }

/* ======================= ole32 ======================= */
void *ddraw_create(void);
void *dsound_create(void) __attribute__((weak));
void *dinput_create(void) __attribute__((weak));
void *dplay_create(const GUID *clsid);
WAPI("ole32.dll", HRESULT, CoInitialize, (void *r)) { return S_OK; }
WAPI("ole32.dll", void, CoUninitialize, (void)) { }
WAPI("ole32.dll", HRESULT, CoCreateInstance, (const GUID *clsid, void *outer, DWORD ctx, const GUID *iid, void **out)) {
    *out = NULL;
    switch (clsid->Data1) {
    case 0xD7B70EE0: *out = ddraw_create(); return S_OK;                                   /* CLSID_DirectDraw */
    case 0x47D4D946: if (dsound_create) { *out = dsound_create(); return *out ? S_OK : E_FAIL; } break; /* CLSID_DirectSound */
    case 0x286F484D: case 0x934A9523: if ((*out = dplay_create(clsid))) return S_OK; break;   /* CLSID_DirectPlay8Peer, CLSID_DirectPlay8Address */
    case 0x25E609E0: if (dinput_create) { *out = dinput_create(); return *out ? S_OK : E_FAIL; } break; /* CLSID_DirectInput */
    }
    ylog("CoCreateInstance: class {%08x-%04x-...} not available", clsid->Data1, clsid->Data2);
    return REGDB_E_CLASSNOTREG;
}
/* Only used by the generic JPEG/GIF picture loader, which no game asset goes through: report failure and the
 * game treats the file as an unsupported image. */
WAPI("ole32.dll", HRESULT, CreateStreamOnHGlobal, (HGLOBAL h, BOOL del, void **out)) { ylog("CreateStreamOnHGlobal: OLE pictures are not supported"); if (out) *out = NULL; return E_NOTIMPL; }
WAPI("oleaut32.dll", HRESULT, OleLoadPicture, (void *stm, LONG size, BOOL run, const GUID *iid, void **out)) { ylog("OleLoadPicture: OLE pictures are not supported"); if (out) *out = NULL; return E_NOTIMPL; }

/* ======================= msacm32 (all game audio is already PCM) ======================= */
WAPI("msacm32.dll", UINT, acmStreamOpen, (void **has, void *had, void *src, void *dst, void *flt, DWORD cb, DWORD inst, DWORD flags)) { ylog("acmStreamOpen: no codecs available"); return 512; }
WAPI("msacm32.dll", UINT, acmStreamClose, (void *has, DWORD f)) { return 0; }
WAPI("msacm32.dll", UINT, acmStreamSize, (void *has, DWORD in, DWORD *out, DWORD f)) { *out = in; return 0; }
WAPI("msacm32.dll", UINT, acmStreamPrepareHeader, (void *has, void *hdr, DWORD f)) { return 0; }
WAPI("msacm32.dll", UINT, acmStreamUnprepareHeader, (void *has, void *hdr, DWORD f)) { return 0; }
WAPI("msacm32.dll", UINT, acmStreamConvert, (void *has, void *hdr, DWORD f)) { return 512; }
WAPI("msacm32.dll", UINT, acmFormatSuggest, (void *had, void *src, void *dst, DWORD cb, DWORD f)) { return 512; }
