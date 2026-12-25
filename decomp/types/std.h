/* Strings, vectors and shared pointers, the way Visual C++ 6 laid them out */
#pragma once
#include "../decomp.h"

/* std::string. The byte in front of the text counts who else uses it, 0xff means it must not be shared */
typedef struct String {
    uint8_t alloc;          /* 0x00  the empty allocator, whatever was on the stack */
    char *text;             /* 0x04 */
    uint32_t length;        /* 0x08 */
    uint32_t room;          /* 0x0c */
} String;
_Static_assert(sizeof(String) == 0x10, "String");

/* std::vector of anything */
typedef struct Vector {
    uint8_t alloc;          /* 0x00 */
    uint8_t *first;         /* 0x04 */
    uint8_t *last;          /* 0x08  one past the last element */
    uint8_t *end;           /* 0x0c  one past the room there is */
} Vector;
_Static_assert(sizeof(Vector) == 0x10, "Vector");

/* a pointer that shares its object: all of them sit on one ring, the last one to let go deletes the object */
typedef struct SharedRef SharedRef;
struct SharedRef {
    uint32_t vtbl;          /* 0x00 */
    void *obj;              /* 0x04 */
    SharedRef *next;        /* 0x08  NULL when it's empty */
    SharedRef *prev;        /* 0x0c */
};
_Static_assert(sizeof(SharedRef) == 0x10, "SharedRef");

/* leaves the ring. The last one out gets rid of the object, `gone` is the code for that */
#define SHARED_REF_LEAVE(self, gone) \
    if ((self)->next) { \
        void *obj = (self)->obj; \
        if ((self)->next == (self)) { if (obj) { gone; } } \
        else { (self)->next->prev = (self)->prev; (self)->prev->next = (self)->next; } \
        (self)->prev = (self)->next = NULL; \
    } \
    (self)->obj = NULL;

/* a virtual function of an object, by its offset in the table */
#define VCALL(obj, slot, ...) CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, obj, 0), slot), obj, ##__VA_ARGS__)
/* the same for a COM object (DirectX and the like) */
#define COM_CALL(object, slot, ...) CALL_STD(FIELD(uint32_t, FIELD(uint32_t, object, 0), slot), object, ##__VA_ARGS__)
enum { COM_RELEASE = 0x08 };

/* a node of a std::map or std::set. The tree's head is one too: its parent is the root, left the first and right the last */
typedef struct TreeNode TreeNode;
struct TreeNode {
    TreeNode *left;         /* 0x00 */
    TreeNode *parent;       /* 0x04 */
    TreeNode *right;        /* 0x08 */
    uint32_t key;           /* 0x0c  the value and the color come after it */
};
_Static_assert(sizeof(TreeNode) == 0x10, "TreeNode");

/* lets go of a string's text */
static inline void Text_Release(void *text)
{
    if (!text) return;
    uint8_t *users = (uint8_t *)text - 1;
    if (*users == 0 || *users == 0xff) CALL(Mem_Free, users);
    else --*users;
}

static inline void String_Reset(String *s) { s->text = NULL; s->length = 0; s->room = 0; }

/* the destructor, written out wherever a string goes away */
static inline void String_Free(String *s) { Text_Release(s->text); String_Reset(s); }

static inline const char *String_Text(const String *s) { return s->text ? s->text : (const char *)ADDR(String_Empty); }

/* The compiler made these once for every type of object. owns: the object is there and this is the first to hold it */
#define GAME_REF_DESTRUCT(addr, name, vtable, gone) \
    GAME_FN(addr, THISCALL, void, name, (SharedRef *self)) { self->vtbl = ADDR(vtable); SHARED_REF_LEAVE(self, gone) self->vtbl = ADDR(BaseRef_Vtable); }
#define GAME_REF_RELEASE(addr, name, gone) \
    GAME_FN(addr, THISCALL, void, name, (SharedRef *self)) { SHARED_REF_LEAVE(self, gone) }
#define GAME_REF_CONSTRUCT(addr, name, vtable) \
    GAME_FN(addr, THISCALL, uint32_t, name, (SharedRef *self, void *obj, uint32_t owns)) { \
        self->obj = obj; self->vtbl = ADDR(vtable); self->next = self->prev = (uint8_t)owns ? self : NULL; return (uint32_t)self; }
#define SHARED_REF_JOIN(self, other) \
    if ((other)->next) { (self)->next = (other); (self)->prev = (other)->prev; (other)->prev->next = (self); (other)->prev = (self); } \
    else (self)->next = (self)->prev = NULL; \
    (self)->obj = (other)->obj;
#define GAME_REF_COPY(addr, name, vtable) \
    GAME_FN(addr, THISCALL, uint32_t, name, (SharedRef *self, SharedRef *other)) { \
        self->vtbl = ADDR(vtable); SHARED_REF_JOIN(self, other) return (uint32_t)self; }
/* the same into memory that may be missing */
#define GAME_REF_COPY_TO(addr, name, vtable) \
    GAME_FN(addr, CDECLCALL, void, name, (SharedRef *self, SharedRef *other)) { \
        if (self) { self->vtbl = ADDR(vtable); SHARED_REF_JOIN(self, other) } }
#define GAME_REF_COPY_NEW(addr, name, vtable) \
    GAME_FN(addr, CDECLCALL, uint32_t, name, (SharedRef *self, SharedRef *other)) { \
        if (self) { self->vtbl = ADDR(vtable); SHARED_REF_JOIN(self, other) } return (uint32_t)self; }
