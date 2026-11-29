/* DirectSound implemented as a software mixer. A mixer thread advances every playing buffer in
 * real time (so "is it still playing?" checks and position notifications behave like on Windows)
 * and writes 44.1 kHz stereo to the host audio ring. */
#define _GNU_SOURCE
#include "win.h"
#include <pthread.h>
#include <math.h>
#include <time.h>
#include <unistd.h>

#define OUT_RATE 44100
#define DSERR_INVALIDPARAM ((HRESULT)0x80070057)
#define DSERR_BUFFERLOST ((HRESULT)0x88780096)
void win_set_event(HANDLE h);

struct sdata { LONG ref; uint8_t *bytes; DWORD size; };
struct notify { DWORD offset; HANDLE ev; };
struct dsb {
    void **vtbl; LONG ref;
    void **notify_vtbl;              /* IDirectSoundNotify lives at &notify_vtbl */
    int primary;
    WORD channels, bits; DWORD rate, freq;
    struct sdata *data;
    double pos;                      /* play cursor in sample frames */
    int playing, looping;
    LONG volume, pan;
    struct notify *notes; int nnotes;
    struct dsb *next;
};
struct dsobj { void **vtbl; LONG ref; };

static pthread_mutex_t g_slock = PTHREAD_MUTEX_INITIALIZER;
static struct dsb *g_buffers;
static pthread_t g_mixer; static int g_mixer_started;

static int frame_bytes(struct dsb *b) { return b->channels * (b->bits / 8); }
static DWORD frames_of(struct dsb *b) { return b->data ? b->data->size / frame_bytes(b) : 0; }
static inline int sample_at(struct dsb *b, DWORD frame, int ch) {
    const uint8_t *p = b->data->bytes + (size_t)frame * frame_bytes(b) + (ch % b->channels) * (b->bits / 8);
    return b->bits == 16 ? *(const int16_t *)p : ((int)*p - 128) << 8;
}
static void fire_notifications(struct dsb *b, double from, double to, int stopped) {
    int fb = frame_bytes(b);
    for (int i = 0; i < b->nnotes; i++) {
        DWORD off = b->notes[i].offset;
        if (off == 0xFFFFFFFF) { if (stopped) win_set_event(b->notes[i].ev); continue; }
        double f = (double)off / fb;
        if (f >= from && f < to) win_set_event(b->notes[i].ev);
    }
}
static void mix(int16_t *out, int nframes) {
    static int32_t acc[4096 * 2];
    memset(acc, 0, sizeof(int32_t) * nframes * 2);
    for (struct dsb *b = g_buffers; b; b = b->next) {
        if (!b->playing || b->primary || !b->data) continue;
        DWORD total = frames_of(b); if (!total) { b->playing = 0; continue; }
        double step = (double)b->freq / OUT_RATE;
        float gain = b->volume <= -10000 ? 0 : powf(10.0f, b->volume / 2000.0f);
        float gl = gain * (b->pan > 0 ? powf(10.0f, -b->pan / 2000.0f) : 1), gr = gain * (b->pan < 0 ? powf(10.0f, b->pan / 2000.0f) : 1);
        double start = b->pos;
        for (int i = 0; i < nframes; i++) {
            if (b->pos >= total) {
                fire_notifications(b, start, total + 1, 0);
                if (b->looping) { b->pos -= total; start = 0; }
                else { b->playing = 0; b->pos = 0; fire_notifications(b, 0, 0, 1); break; }
            }
            DWORD f0 = (DWORD)b->pos, f1 = f0 + 1 < total ? f0 + 1 : (b->looping ? 0 : f0);
            float t = (float)(b->pos - f0);
            int l = sample_at(b, f0, 0), r = sample_at(b, f0, 1);
            l += (int)((sample_at(b, f1, 0) - l) * t); r += (int)((sample_at(b, f1, 1) - r) * t);
            acc[i * 2] += (int)(l * gl); acc[i * 2 + 1] += (int)(r * gr);
            b->pos += step;
        }
        if (b->playing) fire_notifications(b, start, b->pos, 0);
    }
    for (int i = 0; i < nframes * 2; i++) { int v = acc[i]; out[i] = v > 32767 ? 32767 : v < -32768 ? -32768 : v; }
}
/* deterministic mode: the virtual clock asks for exactly n frames each millisecond */
static void det_mix_tick(int n) {
    static int16_t out[4096 * 2];
    while (n > 0) {
        int k = n > 4096 ? 4096 : n; n -= k;
        pthread_mutex_lock(&g_slock); mix(out, k); pthread_mutex_unlock(&g_slock);
        det_audio_hash(out, k);
        int space = host_audio_space();
        host_audio_write(out, k < space ? k : space);
    }
}
static void *mixer_thread(void *arg) {
    struct timespec last; clock_gettime(CLOCK_MONOTONIC, &last);
    double carry = 0;
    static int16_t out[4096 * 2];
    for (;;) {
        usleep(5000);
        struct timespec now; clock_gettime(CLOCK_MONOTONIC, &now);
        double el = (now.tv_sec - last.tv_sec) + (now.tv_nsec - last.tv_nsec) / 1e9; last = now;
        carry += el * OUT_RATE;
        int n = (int)carry; carry -= n;
        if (n > 4096) n = 4096; /* after a stall, drop the backlog instead of bursting */
        if (n <= 0) continue;
        pthread_mutex_lock(&g_slock);
        mix(out, n);
        pthread_mutex_unlock(&g_slock);
        int space = host_audio_space();
        host_audio_write(out, n < space ? n : space);
    }
    return NULL;
}

/* ======================= IDirectSoundNotify ======================= */
#define BUF_OF_NOTIFY(p) ((struct dsb *)((uint8_t *)(p) - offsetof(struct dsb, notify_vtbl)))
static HRESULT WINAPI buf_QI(struct dsb *b, const GUID *iid, void **out);
static ULONG WINAPI buf_AddRef(struct dsb *b);
static ULONG WINAPI buf_Release(struct dsb *b);
static HRESULT WINAPI not_QI(void *n, const GUID *iid, void **out) { return buf_QI(BUF_OF_NOTIFY(n), iid, out); }
static ULONG WINAPI not_AddRef(void *n) { return buf_AddRef(BUF_OF_NOTIFY(n)); }
static ULONG WINAPI not_Release(void *n) { return buf_Release(BUF_OF_NOTIFY(n)); }
static HRESULT WINAPI not_SetNotificationPositions(void *n, DWORD count, const struct notify *pos) {
    struct dsb *b = BUF_OF_NOTIFY(n);
    pthread_mutex_lock(&g_slock);
    free(b->notes); b->notes = NULL; b->nnotes = 0;
    if (count) { b->notes = malloc(count * sizeof *pos); memcpy(b->notes, pos, count * sizeof *pos); b->nnotes = count; }
    pthread_mutex_unlock(&g_slock);
    return S_OK;
}
static void *notify_vtbl[4] = { not_QI, not_AddRef, not_Release, not_SetNotificationPositions };

/* ======================= IDirectSoundBuffer ======================= */
static HRESULT WINAPI buf_QI(struct dsb *b, const GUID *iid, void **out) {
    if (iid->Data1 == 0xb0210783) { b->ref++; *out = &b->notify_vtbl; return S_OK; }   /* IID_IDirectSoundNotify */
    if (iid->Data1 == 0x279AFA85 || iid->Data1 == 0) { b->ref++; *out = b; return S_OK; } /* IID_IDirectSoundBuffer / IUnknown */
    ylog("IDirectSoundBuffer::QueryInterface {%08x-...} unsupported", iid->Data1); *out = NULL; return E_NOINTERFACE;
}
static ULONG WINAPI buf_AddRef(struct dsb *b) { return ++b->ref; }
static ULONG WINAPI buf_Release(struct dsb *b) {
    LONG r = --b->ref; if (r > 0) return r;
    pthread_mutex_lock(&g_slock);
    for (struct dsb **pp = &g_buffers; *pp; pp = &(*pp)->next) if (*pp == b) { *pp = b->next; break; }
    if (b->data && --b->data->ref <= 0) { free(b->data->bytes); free(b->data); }
    free(b->notes);
    pthread_mutex_unlock(&g_slock);
    free(b); return 0;
}
static HRESULT WINAPI buf_GetCaps(struct dsb *b, DWORD *caps) { caps[1] = b->primary ? 1 : 0xe0 | 8; caps[2] = b->data ? b->data->size : 0; caps[3] = 0; caps[4] = 0; return S_OK; }
static HRESULT WINAPI buf_GetCurrentPosition(struct dsb *b, DWORD *play, DWORD *write) {
    pthread_mutex_lock(&g_slock);
    DWORD size = b->data ? b->data->size : 0, fb = frame_bytes(b);
    DWORD p = size ? ((DWORD)b->pos * fb) % size : 0;
    if (play) *play = p;
    if (write) *write = size ? (p + (b->freq / 50) * fb) % size : 0; /* ~20 ms ahead */
    pthread_mutex_unlock(&g_slock);
    return S_OK;
}
static void fill_wfx(struct dsb *b, WORD *w) { w[0] = 1; w[1] = b->channels; *(DWORD *)(w + 2) = b->rate; *(DWORD *)(w + 4) = b->rate * frame_bytes(b); w[6] = frame_bytes(b); w[7] = b->bits; }
static HRESULT WINAPI buf_GetFormat(struct dsb *b, WORD *wfx, DWORD size, DWORD *written) {
    WORD tmp[9] = {0}; fill_wfx(b, tmp);
    if (wfx) memcpy(wfx, tmp, size < 18 ? size : 18);
    if (written) *written = 18;
    return S_OK;
}
static HRESULT WINAPI buf_GetVolume(struct dsb *b, LONG *v) { *v = b->volume; return S_OK; }
static HRESULT WINAPI buf_GetPan(struct dsb *b, LONG *v) { *v = b->pan; return S_OK; }
static HRESULT WINAPI buf_GetFrequency(struct dsb *b, DWORD *f) { *f = b->freq; return S_OK; }
static HRESULT WINAPI buf_GetStatus(struct dsb *b, DWORD *st) { *st = b->playing ? (1 | (b->looping ? 4 : 0)) : 0; return S_OK; }
static HRESULT WINAPI buf_Initialize(struct dsb *b, void *ds, void *desc) { return S_OK; }
static HRESULT WINAPI buf_Lock(struct dsb *b, DWORD off, DWORD bytes, void **p1, DWORD *n1, void **p2, DWORD *n2, DWORD flags) {
    if (!b->data || !b->data->size) return DSERR_INVALIDPARAM;
    DWORD size = b->data->size;
    if (flags & 2) { off = 0; bytes = size; }
    else if (flags & 1) { DWORD w; buf_GetCurrentPosition(b, NULL, &w); off = w; }
    off %= size; if (bytes > size) bytes = size;
    *p1 = b->data->bytes + off;
    if (off + bytes <= size) { *n1 = bytes; if (p2) *p2 = NULL; if (n2) *n2 = 0; }
    else { *n1 = size - off; if (p2) *p2 = b->data->bytes; if (n2) *n2 = bytes - (size - off); }
    return S_OK;
}
static HRESULT WINAPI buf_Play(struct dsb *b, DWORD r1, DWORD prio, DWORD flags) {
    pthread_mutex_lock(&g_slock); b->looping = flags & 1; b->playing = 1; pthread_mutex_unlock(&g_slock); return S_OK;
}
static HRESULT WINAPI buf_SetCurrentPosition(struct dsb *b, DWORD pos) {
    pthread_mutex_lock(&g_slock); b->pos = (double)(pos / frame_bytes(b)); pthread_mutex_unlock(&g_slock); return S_OK;
}
static HRESULT WINAPI buf_SetFormat(struct dsb *b, const WORD *wfx) { return S_OK; }
static HRESULT WINAPI buf_SetVolume(struct dsb *b, LONG v) { b->volume = v > 0 ? 0 : v < -10000 ? -10000 : v; return S_OK; }
static HRESULT WINAPI buf_SetPan(struct dsb *b, LONG v) { b->pan = v > 10000 ? 10000 : v < -10000 ? -10000 : v; return S_OK; }
static HRESULT WINAPI buf_SetFrequency(struct dsb *b, DWORD f) { b->freq = f ? f : b->rate; return S_OK; }
static HRESULT WINAPI buf_Stop(struct dsb *b) {
    pthread_mutex_lock(&g_slock);
    int was = b->playing; b->playing = 0;
    if (was) fire_notifications(b, 0, 0, 1);
    pthread_mutex_unlock(&g_slock);
    return S_OK;
}
static HRESULT WINAPI buf_Unlock(struct dsb *b, void *p1, DWORD n1, void *p2, DWORD n2) { return S_OK; }
static HRESULT WINAPI buf_Restore(struct dsb *b) { return S_OK; }
static void *buf_vtbl[21] = {
    buf_QI, buf_AddRef, buf_Release, buf_GetCaps, buf_GetCurrentPosition, buf_GetFormat, buf_GetVolume, buf_GetPan, buf_GetFrequency,
    buf_GetStatus, buf_Initialize, buf_Lock, buf_Play, buf_SetCurrentPosition, buf_SetFormat, buf_SetVolume, buf_SetPan, buf_SetFrequency,
    buf_Stop, buf_Unlock, buf_Restore,
};
static struct dsb *buf_new(void) {
    struct dsb *b = calloc(1, sizeof *b);
    b->vtbl = buf_vtbl; b->notify_vtbl = notify_vtbl; b->ref = 1; b->channels = 2; b->bits = 16; b->rate = b->freq = OUT_RATE;
    pthread_mutex_lock(&g_slock); b->next = g_buffers; g_buffers = b; pthread_mutex_unlock(&g_slock);
    return b;
}

/* ======================= IDirectSound ======================= */
static HRESULT WINAPI ds_QI(struct dsobj *d, const GUID *iid, void **out) { d->ref++; *out = d; return S_OK; }
static ULONG WINAPI ds_AddRef(struct dsobj *d) { return ++d->ref; }
static ULONG WINAPI ds_Release(struct dsobj *d) { LONG r = --d->ref; if (r <= 0) { free(d); return 0; } return r; }
static HRESULT WINAPI ds_CreateSoundBuffer(struct dsobj *d, const DWORD *desc, struct dsb **out, void *outer) {
    /* DSBUFFERDESC: dwSize, dwFlags, dwBufferBytes, dwReserved, lpwfxFormat */
    struct dsb *b = buf_new();
    if (desc[1] & 1) { b->primary = 1; *out = b; return S_OK; }
    const WORD *wfx = (const WORD *)desc[4];
    if (!wfx || wfx[0] != 1 || !desc[2]) { ylog("CreateSoundBuffer: unsupported format tag %u", wfx ? wfx[0] : 0); buf_Release(b); *out = NULL; return DSERR_INVALIDPARAM; }
    b->channels = wfx[1]; b->rate = b->freq = *(const DWORD *)(wfx + 2); b->bits = wfx[7];
    b->data = calloc(1, sizeof *b->data); b->data->ref = 1; b->data->size = desc[2];
    b->data->bytes = calloc(1, desc[2] + 16);
    if (b->bits == 8) memset(b->data->bytes, 0x80, desc[2]);
    TRACE("CreateSoundBuffer %u bytes, %u Hz, %u ch, %u bit", desc[2], b->rate, b->channels, b->bits);
    *out = b; return S_OK;
}
static HRESULT WINAPI ds_GetCaps(struct dsobj *d, DWORD *caps) {
    DWORD sz = caps[0]; if (sz < 8 || sz > 96) sz = 96;
    memset(caps, 0, sz); caps[0] = sz; caps[1] = 0x1 | 0x2 | 0x4 | 0x8 | 0x10 | 0x100 | 0x200 | 0x400 | 0x800; caps[2] = 8000; caps[3] = 96000; caps[4] = 1;
    return S_OK;
}
static HRESULT WINAPI ds_DuplicateSoundBuffer(struct dsobj *d, struct dsb *orig, struct dsb **out) {
    struct dsb *b = buf_new();
    b->channels = orig->channels; b->bits = orig->bits; b->rate = orig->rate; b->freq = orig->freq; b->volume = orig->volume; b->pan = orig->pan;
    pthread_mutex_lock(&g_slock); b->data = orig->data; if (b->data) b->data->ref++; pthread_mutex_unlock(&g_slock);
    *out = b; return S_OK;
}
static HRESULT WINAPI ds_SetCooperativeLevel(struct dsobj *d, HWND h, DWORD level) { return S_OK; }
static HRESULT WINAPI ds_Compact(struct dsobj *d) { return S_OK; }
static HRESULT WINAPI ds_GetSpeakerConfig(struct dsobj *d, DWORD *cfg) { *cfg = 4; return S_OK; }
static HRESULT WINAPI ds_SetSpeakerConfig(struct dsobj *d, DWORD cfg) { return S_OK; }
static HRESULT WINAPI ds_Initialize(struct dsobj *d, const GUID *g) { return S_OK; }
static void *ds_vtbl[11] = { ds_QI, ds_AddRef, ds_Release, ds_CreateSoundBuffer, ds_GetCaps, ds_DuplicateSoundBuffer, ds_SetCooperativeLevel, ds_Compact, ds_GetSpeakerConfig, ds_SetSpeakerConfig, ds_Initialize };

void *dsound_create(void) {
    struct dsobj *d = calloc(1, sizeof *d); d->vtbl = ds_vtbl; d->ref = 1;
    if (!g_mixer_started) { g_mixer_started = 1; if (g_det) det_set_audio_tick(det_mix_tick); else pthread_create(&g_mixer, NULL, mixer_thread, NULL); }
    ylog("DirectSound object created (software mixer running)");
    return d;
}
