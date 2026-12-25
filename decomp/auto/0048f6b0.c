#include "../decomp.h"

typedef struct Node Node;
typedef struct Tree Tree;

struct Node {
    Node *left;            /* 0x00 */
    Node *parent;          /* 0x04 */
    Node *right;           /* 0x08 */
    uint8_t value[0x10];   /* 0x0c */
    uint32_t color;        /* 0x1c */
};
_Static_assert(offsetof(Node, left) == 0x00 && offsetof(Node, parent) == 0x04 &&
               offsetof(Node, right) == 0x08 && offsetof(Node, value) == 0x0c &&
               offsetof(Node, color) == 0x1c && sizeof(Node) == 0x20, "Node");

struct Tree {
    uint8_t pad0[4];       /* 0x00 */
    Node *header;          /* 0x04 */
    uint8_t pad1[4];       /* 0x08 */
    uint32_t count;        /* 0x0c */
};
_Static_assert(offsetof(Tree, header) == 0x04 && offsetof(Tree, count) == 0x0c, "Tree");

enum { NODE_RED = 0, NODE_BLACK = 1 };

static Node *Tree_NilNode(void) {
    return (Node *)(uintptr_t)PluginSet_Nil;
}

/* Inserts a module reference into the path-sorted red-black tree and rebalances it. */
GAME_FN(0x48f6b0, THISCALL, void *, PluginSet_InsertNode,
        (Tree *self, Node **out, Node *hint, Node *parent, void *value)) {
    uint32_t insert_lock;
    uint32_t left_parent_lock;
    uint32_t left_grandparent_lock;
    uint32_t right_parent_lock;
    uint32_t right_grandparent_lock;

    CALL(CritSec_Enter, &insert_lock);

    Node *node = (Node *)(uintptr_t)CALL(Mem_Alloc, sizeof(Node));
    node->parent = parent;
    node->color = NODE_RED;
    node->left = Tree_NilNode();
    node->right = Tree_NilNode();
    CALL(SharedRef_CopyModule, (void *)&node->value, value);

    self->count = self->count + 1;

    Node *header = self->header;
    if (parent != header && hint == Tree_NilNode()) {
        if ((uint8_t)CALL(Module_IsPathBefore, value, (void *)&parent->value) == 0) {
            parent->right = node;
            header = self->header;
            if (parent == header->right) {
                header->right = node;
            }
            goto inserted;
        }
    }

    parent->left = node;
    header = self->header;
    if (parent == header) {
        header->parent = node;
        header->right = node;
    } else if (parent == header->left) {
        header->left = node;
    }

inserted: ;
    Node *current = node;
    while (current != self->header->parent) {
        Node *parent = current->parent;
        if (parent->color != NODE_RED) {
            break;
        }

        Node *grandparent = parent->parent;
        if (parent == grandparent->left) {
            Node *uncle = grandparent->right;
            if (uncle->color == NODE_RED) {
                parent->color = NODE_BLACK;
                uncle->color = NODE_BLACK;
                grandparent->color = NODE_RED;
                current = grandparent;
            } else {
                if (current == parent->right) {
                    current = parent;
                    CALL(CritSec_Enter, &left_parent_lock);

                    Node *pivot = current;
                    Node *child = pivot->right;
                    pivot->right = child->left;
                    if (child->left != Tree_NilNode()) {
                        child->left->parent = pivot;
                    }
                    child->parent = pivot->parent;

                    Node *rotation_header = self->header;
                    if (pivot == rotation_header->parent) {
                        rotation_header->parent = child;
                    } else {
                        Node *above = pivot->parent;
                        if (pivot == above->left) {
                            above->left = child;
                        } else {
                            above->right = child;
                        }
                    }

                    child->left = pivot;
                    pivot->parent = child;

                    CALL_THIS(AT_CritSec_Leave, &left_parent_lock);
                }

                Node *parent_to_black = current->parent;
                parent_to_black->color = NODE_BLACK;
                Node *parent_again = current->parent;
                Node *grandparent_to_red = parent_again->parent;
                grandparent_to_red->color = NODE_RED;

                Node *pivot = current->parent->parent;
                CALL(CritSec_Enter, &left_grandparent_lock);

                Node *child = pivot->left;
                pivot->left = child->right;
                if (child->right != Tree_NilNode()) {
                    child->right->parent = pivot;
                }
                child->parent = pivot->parent;

                Node *rotation_header = self->header;
                if (pivot == rotation_header->parent) {
                    rotation_header->parent = child;
                } else {
                    Node *above = pivot->parent;
                    if (pivot == above->right) {
                        above->right = child;
                    } else {
                        above->left = child;
                    }
                }

                child->right = pivot;
                pivot->parent = child;

                CALL_THIS(AT_CritSec_Leave, &left_grandparent_lock);
            }
        } else {
            Node *uncle = grandparent->left;
            if (uncle->color == NODE_RED) {
                parent->color = NODE_BLACK;
                uncle->color = NODE_BLACK;
                grandparent->color = NODE_RED;
                current = grandparent;
            } else {
                if (current == parent->left) {
                    current = parent;
                    CALL(CritSec_Enter, &right_parent_lock);

                    Node *pivot = current;
                    Node *child = pivot->left;
                    pivot->left = child->right;
                    if (child->right != Tree_NilNode()) {
                        child->right->parent = pivot;
                    }
                    child->parent = pivot->parent;

                    Node *rotation_header = self->header;
                    if (pivot == rotation_header->parent) {
                        rotation_header->parent = child;
                    } else {
                        Node *above = pivot->parent;
                        if (pivot == above->right) {
                            above->right = child;
                        } else {
                            above->left = child;
                        }
                    }

                    child->right = pivot;
                    pivot->parent = child;

                    CALL_THIS(AT_CritSec_Leave, &right_parent_lock);
                }

                Node *parent_to_black = current->parent;
                parent_to_black->color = NODE_BLACK;
                Node *parent_again = current->parent;
                Node *grandparent_to_red = parent_again->parent;
                grandparent_to_red->color = NODE_RED;

                Node *pivot = current->parent->parent;
                CALL(CritSec_Enter, &right_grandparent_lock);

                Node *child = pivot->right;
                pivot->right = child->left;
                if (child->left != Tree_NilNode()) {
                    child->left->parent = pivot;
                }
                child->parent = pivot->parent;

                Node *rotation_header = self->header;
                if (pivot == rotation_header->parent) {
                    rotation_header->parent = child;
                } else {
                    Node *above = pivot->parent;
                    if (pivot == above->left) {
                        above->left = child;
                    } else {
                        above->right = child;
                    }
                }

                child->left = pivot;
                pivot->parent = child;

                CALL_THIS(AT_CritSec_Leave, &right_grandparent_lock);
            }
        }
    }

    header = self->header;
    Node *root = header->parent;
    root->color = NODE_BLACK;
    *out = node;

    CALL_THIS(AT_CritSec_Leave, &insert_lock);
    return out;
}
