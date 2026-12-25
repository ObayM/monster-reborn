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

/* a virtual function of an object, by its offset in the table */
#define VCALL(obj, slot, ...) CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, obj, 0), slot), obj, ##__VA_ARGS__)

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
