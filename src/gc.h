#ifndef __GC_H
#define __GC_H

#include "common.h"

typedef struct expr* expr_ptr;

DYNARRAY_DECL(expr_ptr);

struct gc {
    struct dynarray(expr_ptr) exprs;
};

#endif  /*__GC_H*/
