/* DirectPlay 8, only as much as the game's LAN duels use. The other player is another copy of the port on the same
 * machine, reached through a unix socket: YGO_LINK=host:/tmp/x for one, YGO_LINK=join:/tmp/x for the other. With YGO_DET
 * their clocks stay in step, so a LAN duel plays out the same way every time. */
#define _GNU_SOURCE
#include "win.h"
#include "gcall.h"
#ifndef __EMSCRIPTEN__
#include <sys/socket.h>
#include <sys/un.h>
#include <poll.h>
#include <unistd.h>
#endif

#define E_PENDING_OK 0x0015800e
#define TOO_SMALL ((HRESULT)0x80158100)
#define NO_PLAYER ((HRESULT)0x80158300)
enum { MSG_ASYNC_DONE = 0xffff0003, MSG_CONNECTED = 0xffff0005, MSG_PLAYER = 0xffff0007, MSG_PLAYER_GONE = 0xffff0009, MSG_HOST_FOUND = 0xffff000b, MSG_DATA = 0xffff0011, MSG_OVER = 0xffff0016 };

/* ---- the wire ---- */
enum { W_CLOCK, W_LOOK, W_HOSTING, W_JOIN, W_WELCOME, W_FULL, W_DATA, W_BYE };
#define DELAY 20   /* ms a packet takes */
struct packet { uint32_t kind, at, size; uint8_t data[]; };
struct waiting { struct waiting *next; struct packet p; };
static struct waiting *g_first, **g_last = &g_first;
static int g_wire = -1; static uint32_t g_told, g_heard;

static void wire_open(void) {
#ifndef __EMSCRIPTEN__
    const char *link = getenv("YGO_LINK"); static int tried;
    if (tried || !link) return;
    tried = 1;
    struct sockaddr_un a = { .sun_family = AF_UNIX }; snprintf(a.sun_path, sizeof a.sun_path, "%s", link + 5);
    int s = socket(AF_UNIX, SOCK_STREAM, 0);
    if (!strncmp(link, "host:", 5)) {
        if (bind(s, (void *)&a, sizeof a) || listen(s, 1) || (g_wire = accept(s, NULL, NULL)) < 0) yfatal("YGO_LINK: cannot wait at %s", a.sun_path);
        close(s);
    } else {
        for (int i = 0; connect(s, (void *)&a, sizeof a); i++) { if (i == 3000) yfatal("YGO_LINK: nobody at %s", a.sun_path); usleep(10000); }
        g_wire = s;
    }
    ylog("DirectPlay: the other player's game is there");
#endif
}
static void wire_send(uint32_t kind, const void *data, uint32_t size) {
#ifndef __EMSCRIPTEN__
    struct packet p = { kind, now_ms(), size };
    if (g_wire >= 0 && send(g_wire, &p, sizeof p, MSG_NOSIGNAL) == sizeof p && size) send(g_wire, data, size, MSG_NOSIGNAL);   /* wire_read notices when the other one is gone */
#endif
}
/* takes in what has arrived; with YGO_DET, waits until the other clock is far enough that nothing earlier can still come */
static void wire_read(void) {
#ifndef __EMSCRIPTEN__
    while (g_wire >= 0) {
        struct pollfd w = { g_wire, POLLIN }; int wait = g_det && g_heard + DELAY <= now_ms();
        if (poll(&w, 1, wait ? -1 : 0) <= 0) break;
        struct packet p;
        struct waiting *got = NULL;
        if (recv(g_wire, &p, sizeof p, MSG_WAITALL) != sizeof p || p.size > 1 << 20 || !(got = (malloc)(sizeof *got + p.size)) || p.size && recv(g_wire, got->p.data, p.size, MSG_WAITALL) != (ssize_t)p.size) {
            (free)(got); close(g_wire); g_wire = -1;
            got = (malloc)(sizeof *got); p = (struct packet){ W_BYE, g_heard, 0 };
        }
        g_heard = p.at; got->next = NULL; got->p.kind = p.kind; got->p.at = g_det ? p.at : now_ms() - DELAY; got->p.size = p.size;
        if (p.kind == W_CLOCK) (free)(got); else { *g_last = got; g_last = &got->next; }
    }
#endif
}

/* ---- IDirectPlay8Address: where a game can be found. There's one place only, so it says nothing ---- */
struct address { void **vtbl; LONG ref; GUID provider; };
static struct address *address_new(void);
COMFN(HRESULT, addr_QI, (struct address *a, const GUID *iid, void **out)) { a->ref++; *out = a; return S_OK; }
COMFN(ULONG, addr_AddRef, (struct address *a)) { return ++a->ref; }
COMFN(ULONG, addr_Release, (struct address *a)) { LONG r = --a->ref; if (r <= 0) { free(a); return 0; } return r; }
COMFN(HRESULT, addr_Duplicate, (struct address *a, struct address **out)) { *out = address_new(); (*out)->provider = a->provider; return S_OK; }
COMFN(HRESULT, addr_SetSP, (struct address *a, const GUID *sp)) { a->provider = *sp; return S_OK; }
COMFN(HRESULT, addr_AddComponent, (struct address *a, const uint16_t *name, const void *data, DWORD size, DWORD type)) { return S_OK; }
COMFN(HRESULT, addr_missing, (struct address *a)) { yfatal("IDirectPlay8Address: this method isn't there"); }
static void *addr_vtbl[22] = { addr_QI, addr_AddRef, addr_Release, addr_missing, addr_missing, addr_Duplicate, addr_missing, addr_missing, addr_missing, addr_missing, addr_missing,
    addr_missing, addr_missing, addr_SetSP, addr_missing, addr_missing, addr_missing, addr_missing, addr_AddComponent, addr_missing, addr_missing, addr_missing };
static struct address *address_new(void) { struct address *a = calloc(1, sizeof *a); a->vtbl = GVTBL(addr_vtbl); a->ref = 1; return a; }

/* ---- IDirectPlay8Peer ---- */
#define NAME 64
struct app { DWORD size, flags; GUID instance, application; DWORD max, current; uint32_t name, password, reserved, reserved_size, app_reserved, app_reserved_size; };
struct player_info { DWORD size, flags; uint32_t name, data; DWORD data_size, player_flags; };
struct hosted { GUID instance, application; DWORD max, current; uint16_t name[NAME]; };
struct peer {
    void **vtbl; LONG ref; uint32_t context, handler;
    struct hosted game; uint16_t names[3][NAME];   /* player 1 is the host, 2 the one who joined */
    uint32_t me, other, joining, looking, handles, look_next;
};
static struct peer *g_peer;

static uint32_t length16(const uint16_t *s) { uint32_t n = 0; while (s && n < NAME - 1 && s[n]) n++; return n; }
static void copy16(uint16_t *to, const uint16_t *from) { uint32_t n = length16(from); memset(to, 0, NAME * 2); if (n) memcpy(to, from, n * 2); }
static uint32_t tell(struct peer *p, uint32_t kind, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g) {
    uint32_t *m = malloc(32), m_[8] = { 32, a, b, c, d, e, f, g }; memcpy(m, m_, 32);
    uint32_t r = GCALL(CONV_STD, p->handler, p->context, kind, m);
    free(m);
    return r;
}
static void leave(struct peer *p, int say) {
    uint32_t me = p->me, other = p->other;
    if (say && (me || p->joining)) wire_send(W_BYE, NULL, 0);
    p->me = p->other = p->joining = 0;
    if (other) tell(p, MSG_PLAYER_GONE, other, 0, 1, 0, 0, 0, 0);
    if (me) tell(p, MSG_PLAYER_GONE, me, 0, 1, 0, 0, 0, 0);
}
static void stop_looking(struct peer *p) { uint32_t h = p->looking; p->looking = 0; if (h) tell(p, MSG_ASYNC_DONE, h, 0, 0x80158120, 0, 0, 0, 0); }

COMFN(HRESULT, peer_QI, (struct peer *p, const GUID *iid, void **out)) { p->ref++; *out = p; return S_OK; }
COMFN(ULONG, peer_AddRef, (struct peer *p)) { return ++p->ref; }
COMFN(ULONG, peer_Release, (struct peer *p)) { LONG r = --p->ref; if (r <= 0) { if (g_peer == p) g_peer = NULL; free(p); return 0; } return r; }
COMFN(HRESULT, peer_Initialize, (struct peer *p, uint32_t context, uint32_t handler, DWORD flags)) { p->context = context; p->handler = handler; g_peer = p; return S_OK; }
COMFN(HRESULT, peer_CancelAsyncOperation, (struct peer *p, uint32_t handle, DWORD flags)) { if (!p->looking) return E_FAIL; stop_looking(p); return S_OK; }
COMFN(HRESULT, peer_Connect, (struct peer *p, struct app *app, struct address *host, struct address *device, void *security, void *credentials, void *data, DWORD size, uint32_t player, uint32_t context, uint32_t *handle, DWORD flags)) {
    *handle = p->joining = ++p->handles; wire_send(W_JOIN, p->names[0], sizeof p->names[0]); return E_PENDING_OK;
}
COMFN(HRESULT, peer_SendTo, (struct peer *p, uint32_t to, const uint32_t *buffers, DWORD count, DWORD timeout, uint32_t context, uint32_t *handle, DWORD flags)) {
    if (!p->other || to != p->other) return NO_PLAYER;
    if (count != 1) yfatal("DirectPlay: a packet in %u parts", count);
    wire_send(W_DATA, (void *)(uintptr_t)buffers[1], buffers[0]);
    if (handle) *handle = ++p->handles;
    return E_PENDING_OK;
}
COMFN(HRESULT, peer_Host, (struct peer *p, struct app *app, struct address **device, DWORD devices, void *security, void *credentials, uint32_t player, DWORD flags)) {
    p->game.application = app->application; p->game.instance = (GUID){ 0x1234, 1 }; p->game.max = app->max; p->game.current = 1;
    copy16(p->game.name, (uint16_t *)(uintptr_t)app->name); copy16(p->names[1], p->names[0]);
    p->me = 1; ylog("DirectPlay: hosting a game");
    tell(p, MSG_PLAYER, 1, 0, 0, 0, 0, 0, 0);
    return S_OK;
}
COMFN(HRESULT, peer_SetPeerInfo, (struct peer *p, struct player_info *info, uint32_t context, uint32_t *handle, DWORD flags)) { if (info->flags & 1) copy16(p->names[0], (uint16_t *)(uintptr_t)info->name); return S_OK; }
COMFN(HRESULT, peer_GetPeerInfo, (struct peer *p, uint32_t player, struct player_info *info, DWORD *size, DWORD flags)) {
    if (!player || player != p->me && player != p->other) return NO_PLAYER;
    uint32_t name = length16(p->names[player]) * 2 + 2, need = sizeof *info + name;
    if (!info || *size < need) { *size = need; return TOO_SMALL; }
    memset(info, 0, sizeof *info); info->size = sizeof *info; info->flags = 1; info->name = (uint32_t)(uintptr_t)(info + 1);
    memcpy(info + 1, p->names[player], name); info->player_flags = (player == p->me ? 2 : 0) | (player == 1 ? 4 : 0);
    return S_OK;
}
COMFN(HRESULT, peer_Close, (struct peer *p, DWORD flags)) { stop_looking(p); leave(p, 1); return S_OK; }
COMFN(HRESULT, peer_EnumHosts, (struct peer *p, struct app *app, struct address *host, struct address *device, void *data, DWORD size, DWORD count, DWORD every, DWORD timeout, uint32_t context, uint32_t *handle, DWORD flags)) {
    *handle = p->looking = ++p->handles; p->look_next = 0; return E_PENDING_OK;
}
COMFN(HRESULT, peer_GetSPCaps, (struct peer *p, const GUID *sp, DWORD *caps, DWORD flags)) { caps[1] = 0x1e; caps[2] = 1; caps[3] = 5; caps[4] = 1500; caps[5] = 1500; return S_OK; }
COMFN(HRESULT, peer_missing, (struct peer *p)) { yfatal("IDirectPlay8Peer: this method isn't there"); }
#define NO peer_missing
static void *peer_vtbl[37] = { peer_QI, peer_AddRef, peer_Release, peer_Initialize, NO, peer_CancelAsyncOperation, peer_Connect, peer_SendTo, NO, peer_Host, NO, NO, NO, NO, NO, NO, NO, NO, NO, NO,
    peer_SetPeerInfo, peer_GetPeerInfo, NO, NO, peer_Close, peer_EnumHosts, NO, NO, NO, NO, NO, NO, NO, peer_GetSPCaps, NO, NO, NO };

static void came(struct peer *p, struct packet *w) {
    switch (w->kind) {
    case W_LOOK: if (p->me == 1) wire_send(W_HOSTING, &p->game, sizeof p->game); break;
    case W_HOSTING: if (p->looking) {
        struct app *app = calloc(1, sizeof *app + NAME * 2); struct hosted *h = (struct hosted *)w->data; struct address *host = address_new(), *device = address_new();
        app->size = sizeof *app; app->instance = h->instance; app->application = h->application; app->max = h->max; app->current = h->current; app->name = (uint32_t)(uintptr_t)(app + 1); memcpy(app + 1, h->name, sizeof h->name);
        tell(p, MSG_HOST_FOUND, (uint32_t)(uintptr_t)host, (uint32_t)(uintptr_t)device, (uint32_t)(uintptr_t)app, 0, 0, 0, 1);
        free(app); addr_Release(host); addr_Release(device); }
        break;
    case W_JOIN:
        if (p->me != 1 || p->other) { wire_send(W_FULL, NULL, 0); break; }
        copy16(p->names[2], (uint16_t *)w->data); p->other = 2; p->game.current = 2; wire_send(W_WELCOME, p->names[1], sizeof p->names[1]); tell(p, MSG_PLAYER, 2, 0, 0, 0, 0, 0, 0);
        break;
    case W_WELCOME: if (p->joining) {
        uint32_t handle = p->joining; p->joining = 0; copy16(p->names[1], (uint16_t *)w->data); copy16(p->names[2], p->names[0]); p->me = 2; p->other = 1;
        tell(p, MSG_PLAYER, 1, 0, 0, 0, 0, 0, 0); tell(p, MSG_PLAYER, 2, 0, 0, 0, 0, 0, 0); tell(p, MSG_CONNECTED, handle, 0, 0, 0, 0, 2, 0); }
        break;
    case W_FULL: if (p->joining) { uint32_t handle = p->joining; p->joining = 0; tell(p, MSG_CONNECTED, handle, 0, 0x80158410, 0, 0, 0, 0); } break;
    case W_DATA: if (p->other) { uint8_t *data = malloc(w->size + 1); memcpy(data, w->data, w->size); tell(p, MSG_DATA, p->other, 0, (uint32_t)(uintptr_t)data, w->size, 0, 0, 0); free(data); } break;
    case W_BYE:
        if (p->me == 1 && p->other) { uint32_t who = p->other; p->other = 0; p->game.current = 1; tell(p, MSG_PLAYER_GONE, who, 0, 3, 0, 0, 0, 0); }
        else if (p->me == 2) { tell(p, MSG_OVER, 0x80158030, 0, 0, 0, 0, 0, 0); leave(p, 0); }
        break;
    }
}
/* once per look at the message queue */
void dplay_poll(void) {
    static int busy;
    wire_open();
    if (busy || g_wire < 0 && !g_first) return;
    busy = 1;
    uint32_t now = now_ms();
    if (now >= g_told + DELAY / 2) { g_told = now; wire_send(W_CLOCK, NULL, 0); }
    if (g_peer && g_peer->looking && now >= g_peer->look_next) { g_peer->look_next = now + 1500; wire_send(W_LOOK, NULL, 0); }
    wire_read();
    while (g_first && g_first->p.at + DELAY <= now) {
        struct waiting *w = g_first; g_first = w->next; if (!g_first) g_last = &g_first;
        if (g_peer) came(g_peer, &w->p);
        (free)(w);
    }
    busy = 0;
}

void *dplay_create(const GUID *clsid) {
    if (clsid->Data1 == 0x934a9523) return address_new();
    if (!getenv("YGO_LINK")) return NULL;
    struct peer *p = calloc(1, sizeof *p); p->vtbl = GVTBL(peer_vtbl); p->ref = 1;
    ylog("DirectPlay object created");
    return p;
}
