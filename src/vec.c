#include <stdlib.h>
#include <string.h>

typedef struct { char **data; size_t len, cap; } vec_t;

void vec_init(vec_t *v) { v->data = NULL; v->len = v->cap = 0; }

int vec_push(vec_t *v, char *item) {
    if (v->len == v->cap) {                       /* full: grow geometrically */
        size_t ncap = v->cap ? v->cap * 2 : 8;    /* double, start at 8 */
        char **nd = realloc(v->data, ncap * sizeof *nd);
        if (!nd) return -1;                        /* out of memory: caller decides */
        v->data = nd; v->cap = ncap;
    }
    v->data[v->len++] = item;
    return 0;
}

void vec_free(vec_t *v, int own_items) {          /* own_items: also free each string? */
    if (own_items) for (size_t i = 0; i < v->len; i++) free(v->data[i]);
    free(v->data);
    v->data = NULL; v->len = v->cap = 0;
}
