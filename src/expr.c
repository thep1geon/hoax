#include <stdio.h>

#include "expr.h"
#include "native.h"

DYNARRAY_IMPL_S(expr);
SMAP_IMPL_S(expr);

struct arena expr_arena = {0};

struct expr* expr_box(struct expr expr) {
    struct expr* boxed_expr = arena_alloc(&expr_arena, sizeof(*boxed_expr));
    assert(boxed_expr != NULL);
    *boxed_expr = expr;

    return boxed_expr;
}

struct expr* expr_new() {
    struct expr expr = {0};
    return expr_box(expr);
}

struct expr* expr_new_nil() {
    struct expr* expr = expr_new();

    expr->type = EXPR_NIL;

    return expr;
}

struct expr* expr_new_boolean(bool boolean) {
    struct expr* expr = expr_new();

    expr->type = EXPR_BOOLEAN;
    expr->boolean = boolean;

    return expr;
}

struct expr* expr_new_integer(i64 integer) {
    struct expr* expr = expr_new();

    expr->type = EXPR_INTEGER;
    expr->integer = integer;

    return expr;
}

struct expr* expr_new_symbol(char* symbol, u8 length) {
    struct expr* expr = expr_new();

    expr->type = EXPR_SYMBOL;
    expr->symbol = symbol;
    expr->length = length;

    return expr;
}

struct expr* expr_new_cons(struct expr* car, struct expr* cdr) {
    struct expr* expr = expr_new();

    expr->type = EXPR_CONS;
    expr->cons.car = car;
    expr->cons.cdr = cdr;

    return expr;
}

struct expr* expr_new_native(native_fn fn, u8 arity) {
    struct expr* expr = expr_new();

    expr->type = EXPR_NATIVE;
    expr->native = fn;
    expr->arity = arity;

    return expr;
}

struct expr expr_create_nil() {
    struct expr expr = {0};
    expr.type = EXPR_NIL;

    return expr;
}

struct expr expr_create_boolean(bool boolean) {
    struct expr expr = {0};

    expr.type = EXPR_BOOLEAN;
    expr.boolean = boolean;

    return expr;
}

struct expr expr_create_integer(i64 integer) {
    struct expr expr = {0};
    expr.type = EXPR_INTEGER;
    expr.integer = integer;

    return expr;
}

struct expr expr_create_symbol(char* symbol, u8 length) {
    struct expr expr = {0};
    expr.type = EXPR_SYMBOL;
    expr.symbol = symbol;
    expr.length = length;

    return expr;
}

struct expr expr_create_cons(struct expr* car, struct expr* cdr) {
    struct expr expr = {0};
    expr.type = EXPR_CONS;
    expr.cons.car = car;
    expr.cons.cdr = cdr;

    return expr;
}

struct expr expr_create_native(native_fn fn, u8 arity) {
    struct expr expr = {0};
    expr.type = EXPR_NATIVE;
    expr.native = fn;
    expr.arity = arity;

    return expr;
}

u8 nilp     (struct expr* expr) { return expr && expr->type == EXPR_NIL; }
u8 boolp    (struct expr* expr) { return expr && expr->type == EXPR_BOOLEAN; }
u8 integerp (struct expr* expr) { return expr && expr->type == EXPR_INTEGER; }
u8 symbolp  (struct expr* expr) { return expr && expr->type == EXPR_SYMBOL; }
u8 consp    (struct expr* expr) { return expr && expr->type == EXPR_CONS; }
u8 nativep  (struct expr* expr) { return expr && expr->type == EXPR_NATIVE; }

void expr_print(struct expr* expr) {
    expr_fprint(stdout, expr);
}

void expr_println(struct expr* expr) {
    expr_fprintln(stdout, expr);
}

void expr_fprint(FILE* stream, struct expr* expr) {
    if (!expr) return;
    switch ((enum expr_type) expr->type) {
        case EXPR_NIL:
            fprintf(stream, "nil");
            break;
        case EXPR_INTEGER:
            fprintf(stream, "%ld", expr->integer);
            break;
        case EXPR_SYMBOL:
            fprintf(stream, "%.*s", (i32)expr->length, expr->symbol);
            break;
        case EXPR_CONS:
            fprintf(stream, "(");
            expr_fprint(stream, CAR(expr));
            fprintf(stream, " . ");
            expr_fprint(stream, CDR(expr));
            fprintf(stream, ")");
            break;
        case EXPR_BOOLEAN:
            fprintf(stream, expr->boolean ? "T" : "F");
            break;
        case EXPR_NATIVE:
            fprintf(stream, "<native fn>");
            break;
    }
}

void expr_fprintln(FILE* stream, struct expr* expr) {
    expr_fprint(stream, expr);
    putchar('\n');
}

bool expr_is_truthy(struct expr* expr) {
    if (!expr) return false;
    switch (expr->type) {
        case EXPR_NIL:
            return false;
        case EXPR_BOOLEAN:
            return expr->boolean;
        case EXPR_INTEGER:
            return expr->integer != 0;
        case EXPR_CONS:
            return expr->length != 0;
        case EXPR_NATIVE:
            return expr->native != NULL;
        case EXPR_SYMBOL:
            UNIMPLEMENTED();
   }

    return false;
}

static u8 __expr_cons_length(struct expr* expr, u8 acc) {
    if (!consp(CDR(expr))) return acc;

    return __expr_cons_length(CDR(expr), acc+1);
}

u8 expr_cons_length(struct expr* expr) {
    if (!consp(expr)) return 0;
    return __expr_cons_length(expr, 1);
}

struct expr* expr_cons_append(struct expr* list, struct expr* expr) {
    struct expr* cdr;
    if (list == NULL) return expr_new_cons(expr, NULL);

    cdr = list->cons.cdr;


    list->cons.cdr = expr_cons_append(cdr, expr);
    return list;
}

struct expr* __expr_cons_reverse(struct expr* list, struct expr* acc) {
    if (expr_cons_length(list) == 0) return acc;
    return __expr_cons_reverse(list->cons.cdr, expr_new_cons(list->cons.car, acc));
}

struct expr* expr_cons_reverse(struct expr* list) {
    return __expr_cons_reverse(list, 0);
}

struct expr* expr_native_call(struct expr* func, struct expr* args) {
    assert(func && nativep(func));

    return func->native(args);
}
