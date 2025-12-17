#ifndef __EXPR_H
#define __EXPR_H

#include "arena.h"
#include "common.h"
#include "native.h"

/* @TODO: Implement dynamic symbols */
/* @TODO: Implement strings */
/* @TODO: Implement floating point numbers */
/* @TODO: Implement some sort of garbage collection for the "heap" */

struct expr;

enum expr_type {
    EXPR_NIL,
    EXPR_BOOLEAN,
    EXPR_INTEGER,
    EXPR_CONS,
    EXPR_SYMBOL,
    EXPR_NATIVE,
};

struct cons {
    struct expr* car;
    struct expr* cdr;
};

struct expr {
    /* This union is to not exceed 8 bytes (a pointer) in size */
    union {
        bool boolean;
        i64 integer;
        /* 
         * Owned string. When the expr is freed so should the string if it's
         * pointing to a string.
         *
         * The length of this string is stored outside of the union to bypass
         * the padding of a struct of a pointer and a u8 inside of the union.
         * */
        char* symbol;
        native_fn native;
        struct cons cons;
    };

    struct file_location loc; /* only used for exprs that come from parsing */
    u8 type;

    union {
        u8 length; /* used for the length of strings, symbols, and lists */
        u8 arity; /* used for the number of arguments a function or closure take */
    };

    u8 marked;

    u8 padding;
};

DYNARRAY_DECL_S(expr);
SMAP_DECL_S(expr);

extern struct arena expr_arena;

struct expr* expr_box(struct expr expr);

/* 
 * *_new / *_free       -> for heap allocated objects and whatnot.
 *
 * *_create / *_destriy -> for stack allocated objects though they might contain
 *                         heap allocated pointers inside.
 * */

struct expr* expr_new();
struct expr* expr_new_nil();
struct expr* expr_new_boolean(bool boolean);
struct expr* expr_new_integer(i64 integer);
struct expr* expr_new_symbol(char* symbol, u8 length);
struct expr* expr_new_cons(struct expr* car, struct expr* cdr);
struct expr* expr_new_native(native_fn fn, u8 arity);

struct expr expr_create();
struct expr expr_create_nil();
struct expr expr_create_boolean(bool boolean);
struct expr expr_create_integer(i64 integer);
struct expr expr_create_symbol(char* symbol, u8 length);
struct expr expr_create_cons(struct expr* car, struct expr* cdr);
struct expr expr_create_native(native_fn fn, u8 arity);

bool expr_mark(struct expr* expr);

#define CAR(e) ((e)->cons.car)
#define CDR(e) ((e)->cons.cdr)

u8 nilp(struct expr* expr);
u8 booleanp(struct expr* expr);
u8 integerp(struct expr* expr);
u8 symbolp(struct expr* expr);
u8 consp(struct expr* expr);
u8 nativep(struct expr* expr);

void expr_fprint(FILE* stream, struct expr* expr);
void expr_fprintln(FILE* stream, struct expr* expr);
void expr_print(struct expr* expr);
void expr_println(struct expr* expr);

bool expr_is_truthy(struct expr* expr);

u8 expr_cons_length(struct expr* cons);
struct expr* expr_cons_append(struct expr* list, struct expr* expr);
struct expr* expr_cons_reverse(struct expr* list);

struct expr* expr_native_call(struct expr* func, struct expr* args);

#endif  /*__EXPR_H*/
