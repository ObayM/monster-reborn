/* Logic_error, length_error, out_of_range */
#include "../types/exceptions.h"

GAME_FN(0x5c1ad6, CDECLCALL, void, String_ThrowLengthError, (void)) {
    String message = {0};
    CALL(String_Tidy, &message, 0);
    CALL(String_AssignN, &message, STR(0x5ddc50, "string too long"), CALL(Crt_StrLen, STR(0x5ddc50, "string too long")));
    LogicError error;
    CALL(LogicError_Construct, &error, &message);
    error.base.vtbl = ADDR(LengthError_Vtable);
    CALL(Crt_ThrowException, &error, 0x5e8f98);
}

/* logic_error's constructor: an exception with a blank message and a copy of the given text. */
GAME_FN(0x5c1b30, THISCALL, uint32_t, LogicError_Construct, (LogicError *self, const String *text)) {
    uint32_t blank[2];
    blank[0] = (uint32_t)self;
    blank[1] = ADDR(String_Blank);
    CALL(RefStr_Construct, self, &blank[1]);

    self->text.alloc = text->alloc;
    CALL(String_Tidy, &self->text, 0);
    CALL(String_AssignSub, &self->text, text, 0, String_NoPosition);

    self->base.vtbl = ADDR(LogicError_Vtable);
    return (uint32_t)self;
}

/* returns the message text, falling back to a global empty string when there is none */
GAME_FN(0x5c1b94, THISCALL, uint32_t, LogicError_What, (const LogicError *self)) {
    const char *text = self->text.text;
    if (!text) {
        text = (const char *)&String_Empty;
    }
    return (uint32_t)text;
}

/* logic_error::_Doraise: throws a copy of itself */
GAME_FN(0x5c1ba1, THISCALL, void, LogicError_ThrowCopy, (const LogicError *self)) {
    LogicError copy;
    CALL(LogicError_CopyConstruct, &copy, self);
    CALL(Crt_ThrowException, &copy, ADDR(LogicError_ThrowInfo));
}

/* destroys the member string at +0xc, then chains to the base ~exception */
GAME_FN(0x5c1bbe, THISCALL, uint32_t, LogicError_Destruct, (LogicError *self)) {
    self->base.vtbl = ADDR(LogicError_Vtable);
    CALL(String_Tidy, &self->text, 1);
    return CALL(Exception_Destruct, self);
}

GAME_DELETE(0x5c1bfb, LogicError_Delete, LogicError_Destruct)

/* copy constructor: builds the base, then copies the member string from the argument */
GAME_FN(0x5c1c17, THISCALL, uint32_t, LogicError_CopyConstruct, (LogicError *self, const LogicError *arg)) {
    CALL(StrObj_Construct, self, arg);

    self->text.alloc = arg->text.alloc;
    CALL(String_Tidy, &self->text, 0);
    CALL(String_AssignSub, &self->text, &arg->text, 0, String_NoPosition);

    self->base.vtbl = ADDR(LogicError_Vtable);
    return (uint32_t)self;
}

/* destructor for a length_error: sets its vtable, releases the message string, then destroys the base */
GAME_FN(0x5c1c74, THISCALL, uint32_t, LengthError_Destruct, (LogicError *self)) {
    self->base.vtbl = ADDR(LogicError_Vtable);
    CALL(String_Tidy, &self->text, 1);
    return CALL(Exception_Destruct, self);
}

/* length_error::_Doraise: throws a copy of itself */
GAME_FN(0x5c1cb1, THISCALL, void, LengthError_Raise, (const void *self)) {
    uint32_t error[7];
    CALL(LengthError_CopyConstruct, error, self);
    CALL(Crt_ThrowException, error, ADDR(LengthError_ThrowInfo));
}

GAME_DELETE(0x5c1cce, LengthError_Delete, LengthError_Destruct)

/* constructor: runs the base-class copy constructor, then installs this class's vtable */
GAME_FN(0x5c1cea, THISCALL, void *, LengthError_CopyConstruct, (void *self, uint32_t arg)) {
    CALL(LogicError_CopyConstruct, self, arg);
    FIELD(void *, self, 0) = (void *)ADDR(LengthError_Vtable);
    return self;
}

/* std::_Xran: throws out_of_range("invalid string position") */
GAME_FN(0x5c1d02, CDECLCALL, void, String_ThrowOutOfRange, (void)) {
    String text = { 0 };
    LogicError error;

    CALL(String_Tidy, &text, 0);
    CALL(String_AssignN, &text, STR(0x5ddc80, "invalid string position"), CALL(Crt_StrLen, STR(0x5ddc80, "invalid string position")));
    CALL(LogicError_Construct, &error, &text);
    error.base.vtbl = ADDR(OutOfRange_Vtable);
    CALL(Crt_ThrowException, &error, ADDR(OutOfRange_ThrowInfo));
}

/* destructor for an out_of_range: sets its vtable, releases the message string, then destroys the base */
GAME_FN(0x5c1d5c, THISCALL, uint32_t, OutOfRange_Destruct, (LogicError *self)) {
    self->base.vtbl = ADDR(LogicError_Vtable);
    CALL(String_Tidy, &self->text, 1);
    return CALL(Exception_Destruct, self);
}

/* out_of_range::_Doraise: throws a copy of itself */
GAME_FN(0x5c1d99, THISCALL, void, OutOfRange_Raise, (const void *self)) {
    uint32_t error[7];
    CALL(OutOfRange_CopyConstruct, error, self);
    CALL(Crt_ThrowException, error, ADDR(OutOfRange_ThrowInfo));
}

GAME_DELETE(0x5c1db6, OutOfRange_Delete, OutOfRange_Destruct)

/* constructor: runs the base-class copy constructor, then installs this class's vtable */
GAME_FN(0x5c1dd2, THISCALL, uint32_t *, OutOfRange_CopyConstruct, (uint32_t *self, uint32_t param)) {
    CALL(LogicError_CopyConstruct, self, param);
    self[0] = ADDR(OutOfRange_Vtable);
    return self;
}

GAME_DELETE(0x5c5fa9, Exception_Delete, Exception_Destruct)

/* a counted string: the text sits in one allocation, refcount says how many objects share it */
typedef struct RefStr RefStr;

struct RefStr {
    void *vtbl;   /* 0x00 */
    char *str;    /* 0x04 */
    int refcount; /* 0x08 */
};
_Static_assert(offsetof(RefStr, vtbl) == 0 && offsetof(RefStr, str) == 4 && offsetof(RefStr, refcount) == 8, "RefStr");

/* makes a counted string holding a copy of the text */
GAME_FN(0x5c5fc5, THISCALL, RefStr *, RefStr_Construct, (RefStr *self, const char **src)) {
    self->vtbl = (void *)ADDR(Exception_Vtable);
    uint32_t length = CALL(Crt_StrLen, *src);
    char *text = (char *)CALL(Mem_Alloc, length + 1);
    self->str = text;
    if (text) CALL(Crt_StrCopy, text, *src);
    self->refcount = 1;
    return self;
}

typedef struct StrObj StrObj;

struct StrObj {
    uint32_t *vtbl;   /* 0x00 */
    char *data;       /* 0x04 */
    uint32_t len;     /* 0x08 */
};
_Static_assert(offsetof(StrObj, vtbl) == 0 && offsetof(StrObj, data) == 4 && offsetof(StrObj, len) == 8, "StrObj");

/* copies a string object; with no text of its own it shares the source's pointer */
GAME_FN(0x5c6002, THISCALL, StrObj *, StrObj_Construct, (StrObj *self, StrObj *src)) {
    self->vtbl = (uint32_t *)ADDR(Exception_Vtable);
    self->len = src->len;
    if (src->len == 0) {
        self->data = src->data;
    } else {
        self->data = (char *)CALL(Mem_Alloc, CALL(Crt_StrLen, src->data) + 1);
        if (self->data) CALL(Crt_StrCopy, self->data, src->data);
    }
    return self;
}

/* exception::~exception, frees the message it owns */
GAME_FN(0x5c604c, THISCALL, void, Exception_Destruct, (Exception *self)) {
    self->vtbl = ADDR(Exception_Vtable);
    if (self->owns_message) CALL(Mem_Free, self->message);
}

/* returns the exception's message, falling back to a default when it has none */
GAME_FN(0x5c6062, THISCALL, uint32_t, Exception_GetMessage, (Exception *self)) {
    if (self->message == 0) {
        return STR(0x5ddd98, "Unknown exception");
    }
    return (uint32_t)self->message;
}
