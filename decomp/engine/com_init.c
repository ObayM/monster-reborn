/* CoInitialize counted per thread */
#include "../decomp.h"

/* constructs the global lock, then registers its destructor to run at exit */
GAME_FN(0x4954d0, CDECLCALL, uint32_t, Com_StaticInitLock, (void)) {
    CALL(Com_ConstructLock);
    return CALL(Com_RegisterLockExit);
}

/* constructs the global lock */
GAME_FN(0x4954e0, CDECLCALL, uint32_t, Com_ConstructLock, (void)) {
    return CALL(Lockable_Construct, &Com_Lock);
}

/* registers the lock destructor to run at exit */
GAME_FN(0x4954f0, CDECLCALL, uint32_t, Com_RegisterLockExit, (void)) {
    return CALL(Exit_Register, AT_Com_DestructLock);
}

/* destructs the global lock, once */
GAME_FN(0x495500, THISCALL, void, Com_DestructLock, (void *self)) {
    if (!(Com_LockExitGuard & 1)) {
        Com_LockExitGuard |= 1;
        CALL(Lockable_Destruct, &Com_Lock);
    }
}

/* constructs the counts map, then registers its cleanup to run at exit */
GAME_FN(0x495520, CDECLCALL, uint32_t, Com_StaticInitCounts, (void)) {
    CALL(Com_ConstructCounts);
    return CALL(Com_RegisterCountsExit);
}

/* passes two bytes of its uninitialized stack slot to ComMap_Construct */
GAME_FN(0x495530, CDECLCALL, uint32_t, Com_ConstructCounts, (void)) {
    uint8_t stack2 = ORIG_STACK(uint8_t, 0x2);
    uint8_t stack3 = ORIG_STACK(uint8_t, 0x3);
    return CALL(ComMap_Construct, (void *)ADDR(Com_Counts), &stack3, &stack2);
}

/* registers the cleanup/exit callback at Com_DestructCounts */
GAME_FN(0x495550, CDECLCALL, uint32_t, Com_RegisterCountsExit, (void)) {
    return CALL(Exit_Register, AT_Com_DestructCounts);
}

/* tears down the thread-count map and drops the shared nil node's reference once */
GAME_FN(0x495560, CDECLCALL, void, Com_DestructCounts, (void)) {
    if (Com_LockExitGuard & 2)
        return;
    Com_LockExitGuard |= 2;

    uint32_t map = ADDR(Com_Counts);
    uint32_t end = Com_CountsHead;
    uint32_t begin = *(uint32_t *)end;
    CALL(ComMap_EraseRange, ADDR(Com_Counts), &map, begin, end);

    CALL(Mem_Free, Com_CountsHead);
    Com_CountsHead = 0;
    Com_CountsSize = 0;

    CALL(CritSec_Enter, &map);
    uint32_t users = ComMap_NilUsers - 1;
    ComMap_NilUsers = users;
    if (users == 0) {
        CALL(Mem_Free, ComMap_Nil);
        ComMap_Nil = 0;
    }
    CALL_THIS(AT_CritSec_Leave, &map);
}

/* per-thread COM init: bump the thread's refcount in a map under a lock, call CoInitialize on first use; returns 1 if it failed */
GAME_FN(0x4955f0, CDECLCALL, uint32_t, Com_InitThread, (void)) {
    uint32_t tid = WIN32(GetCurrentThreadId);
    CALL(Lockable_Enter, ADDR(Com_Lock));

    uint32_t iterator[2];
    uint32_t *slot = (uint32_t *)CALL(ComMap_Find, ADDR(Com_Counts), iterator, &tid);
    uint32_t node = *slot;
    uint32_t previous;
    if (node == Com_CountsHead) {
        previous = 0;
        uint32_t pair[2];
        pair[0] = tid;
        pair[1] = 1;
        uint32_t inserted[2];
        CALL(ComMap_Insert, ADDR(Com_Counts), inserted, pair);
    } else {
        previous = FIELD(uint32_t, node, 0x10);
        FIELD(uint32_t, node, 0x10) = previous + 1;
    }
    CALL(Lockable_Leave, ADDR(Com_Lock));

    if (previous != 0)
        return 0;
    if (WIN32(CoInitialize, 0) != 0)
        return 1;
    return 0;
}

/* drops the current thread's COM init refcount; on reaching zero calls CoUninitialize and erases the entry */
GAME_FN(0x495690, CDECLCALL, void, Com_ReleaseThread, (void)) {
    uint32_t thread_id;
    uint32_t found;
    uint32_t head;
    uint32_t end;
    uint32_t *link;
    uint32_t node;
    int32_t count;

    thread_id = WIN32(GetCurrentThreadId);
    CALL(Lockable_Enter, ADDR(Com_Lock));
    found = CALL(ComMap_LowerBound, ADDR(Com_Counts), &thread_id);
    end = Com_CountsHead;
    if (found == end || thread_id < FIELD(uint32_t, found, 0xc)) {
        head = end;
        link = &head;
    } else {
        link = &found;
    }
    node = *link;
    if (node != end) {
        count = FIELD(int32_t, node, 0x10) - 1;
        FIELD(int32_t, node, 0x10) = count;
        if (count == 0) {
            WIN32(CoUninitialize);
            CALL(ComMap_Erase, ADDR(Com_Counts), &head, node);
        }
        CALL(Lockable_Leave, ADDR(Com_Lock));
    }
}

/* a node of the map's tree: three links, the stored key/value pair, and the nil flag.
 * Only the links and the flag are touched here */
typedef struct MapNode {
    struct MapNode *left;    /* 0x00 */
    struct MapNode *parent;  /* 0x04 */
    struct MapNode *right;   /* 0x08 */
    uint32_t pair[2];        /* 0x0c */
    uint32_t is_nil;         /* 0x14 */
} MapNode;

/* constructs an empty map: copies the two one-byte compare/allocator objects and creates the shared nil node once */
GAME_FN(0x495720, THISCALL, uint32_t, ComMap_Construct, (uint8_t *self, uint8_t *alloc, uint8_t *compare)) {
    uint32_t dummy[2];
    self[0] = *compare;
    self[1] = *alloc;
    self[8] = 0;
    CALL(CritSec_Enter, &dummy[0]);

    if (ComMap_Nil == 0) {
        MapNode *nil = (MapNode *)CALL(Mem_Alloc, 0x18);
        nil->parent = NULL;
        nil->is_nil = 1;
        ComMap_Nil = (uint32_t)nil;
        nil->left = NULL;
        *(uint32_t *)(ComMap_Nil + 8) = 0;
    }
    ComMap_NilUsers++;

    uint32_t nil = ComMap_Nil;
    MapNode *header = (MapNode *)CALL(Mem_Alloc, 0x18);
    header->parent = (MapNode *)nil;
    header->is_nil = 0;
    FIELD(uint32_t, self, 4) = (uint32_t)header;
    FIELD(uint32_t, self, 0xc) = 0;
    header->left = header;

    header = (MapNode *)FIELD(uint32_t, self, 4);
    header->right = header;
    CALL_THIS(AT_CritSec_Leave, &dummy[0]);
    return (uint32_t)self;
}
