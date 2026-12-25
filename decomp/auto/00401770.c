#include "../pixels.h"
#include "../types/session.h"

typedef struct HostDesc HostDesc;
typedef struct HostAnnounce HostAnnounce;

/* the 0x48-byte descriptor an announcement carries */
struct HostDesc {
    uint32_t unknown00[2];  /* 0x00 */
    uint32_t compare[4];    /* 0x08  the fields two announcements are matched by */
    uint32_t unknown18[4];  /* 0x18 */
    uint32_t field28;       /* 0x28 */
    uint32_t field2c;       /* 0x2c */
    uint32_t text;          /* 0x30  wide string, 0 when there is none */
    uint32_t padding[5];    /* 0x34 */
};
_Static_assert(sizeof(HostDesc) == 0x48 &&
               offsetof(HostDesc, compare) == 0x08 &&
               offsetof(HostDesc, text) == 0x30, "HostDesc");

struct HostAnnounce {
    uint32_t unknown0;          /* 0x00 */
    uint32_t host_address;      /* 0x04  IDirectPlay8Address */
    uint32_t device_address;    /* 0x08  IDirectPlay8Address */
    HostDesc *desc;             /* 0x0c */
};
_Static_assert(offsetof(HostAnnounce, host_address) == 0x04 &&
               offsetof(HostAnnounce, device_address) == 0x08 &&
               offsetof(HostAnnounce, desc) == 0x0c, "HostAnnounce");

/* adds a host announcement to the session's list: reuses a host that has gone quiet or appends a new one */
GAME_FN(0x401770, THISCALL, uint32_t, Session_AddHost, (Session *self, HostAnnounce *announce)) {
    HostDesc *desc;
    HostDesc *newDesc;
    HostDesc *copyDesc;
    HostDesc *announceDesc;
    SessionHost *sentinel;
    SessionHost *head;
    SessionHost *host;
    SessionHost *tail;
    SessionHost *fresh;
    uint32_t critAddr;
    uint32_t i;
    uint32_t obj;
    uint32_t vtbl;
    uint32_t fn;
    uint32_t len;
    uint32_t size;
    uint32_t newText;
    uint32_t srcText;
    uint32_t dstText;
    uint32_t now;
    uint32_t *dst;
    uint32_t *src;
    int matched;
    int foundInactive;

    desc = announce->desc;
    if (desc->field2c >= desc->field28) {
        return 0;
    }

    critAddr = (uint32_t)(uintptr_t)&self->lock;
    WIN32(EnterCriticalSection, critAddr);

    sentinel = &self->hosts;
    head = sentinel->next;
    newDesc = announce->desc;

    host = head;
    matched = 0;
    if (host != sentinel) {
        for (;;) {
            desc = (HostDesc *)(uintptr_t)host->desc;
            if (newDesc->compare[0] == desc->compare[0] &&
                newDesc->compare[1] == desc->compare[1] &&
                newDesc->compare[2] == desc->compare[2] &&
                newDesc->compare[3] == desc->compare[3]) {
                matched = 1;
                break;
            }
            host = host->next;
            if (host == sentinel) {
                break;
            }
        }
    }

    if (!matched) {
        host = head;
        self->hosts_changed = 1;
        foundInactive = 0;

        if (host != sentinel) {
            while (host->active != 0) {
                host = host->next;
                if (host == sentinel) {
                    break;
                }
            }
            if (host != sentinel) {
                i = Session_NextHostId + 1;
                Session_NextHostId = i;
                host->id = i;
                foundInactive = 1;
            }
        }

        if (!foundInactive) {
            host = head;
            tail = host->next;
            while (tail != sentinel) {
                host = tail;
                tail = host->next;
            }

            fresh = (SessionHost *)(uintptr_t)CALL(Mem_Alloc, 0x1c);
            if (fresh != NULL) {
                for (i = 0; i < 7; i++) {
                    ((uint32_t *)fresh)[i] = 0;
                }
                i = Session_NextHostId + 1;
                Session_NextHostId = i;
                fresh->id = i;
                host->next = fresh;
                host = fresh;
                fresh->next = sentinel;
            } else {
                host->next = NULL;
                *(volatile uint32_t *)0x18 = (uint32_t)(uintptr_t)sentinel;
                return 0;
            }
        }
    }

    if (host->desc != 0) {
        if (((HostDesc *)(uintptr_t)host->desc)->text != 0) {
            CALL(Mem_Free, ((HostDesc *)(uintptr_t)host->desc)->text);
            ((HostDesc *)(uintptr_t)host->desc)->text = 0;
        }
        if (host->desc != 0) {
            CALL(Mem_Free, host->desc);
            host->desc = 0;
        }
    }

    obj = host->host_address;
    if (obj != 0) {
        vtbl = *(uint32_t *)(uintptr_t)obj;
        fn = *(uint32_t *)(uintptr_t)(vtbl + 8);
        CALL_STD(fn, obj);
        host->host_address = 0;
    }

    obj = host->device_address;
    if (obj != 0) {
        vtbl = *(uint32_t *)(uintptr_t)obj;
        fn = *(uint32_t *)(uintptr_t)(vtbl + 8);
        CALL_STD(fn, obj);
        host->device_address = 0;
    }

    obj = announce->host_address;
    vtbl = *(uint32_t *)(uintptr_t)obj;
    fn = *(uint32_t *)(uintptr_t)(vtbl + 0x14);
    CALL_STD(fn, obj, &host->host_address);

    obj = announce->device_address;
    vtbl = *(uint32_t *)(uintptr_t)obj;
    fn = *(uint32_t *)(uintptr_t)(vtbl + 0x14);
    CALL_STD(fn, obj, &host->device_address);

    host->desc = CALL(Mem_Alloc, 0x48);
    copyDesc = announce->desc;
    dst = (uint32_t *)(uintptr_t)host->desc;
    src = (uint32_t *)(uintptr_t)copyDesc;
    for (i = 0; i < 0x12; i++) {
        dst[i] = src[i];
    }

    announceDesc = announce->desc;
    if (announceDesc->text != 0) {
        len = CALL(WideStr_Len, announceDesc->text);
        size = len * 2 + 2;
        newText = CALL(Mem_Alloc, size);
        ((HostDesc *)(uintptr_t)host->desc)->text = newText;

        announceDesc = announce->desc;
        srcText = announceDesc->text;
        dstText = ((HostDesc *)(uintptr_t)host->desc)->text;
        CALL(WideStr_Copy, dstText, srcText);
    }

    now = WIN32(timeGetTime);
    host->heard_at = now;
    host->active = 1;
    WIN32(LeaveCriticalSection, critAddr);

    return 0;
}
