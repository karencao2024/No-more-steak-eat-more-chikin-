#include "vector.h"

vector_t vec_get_unit(vector_t v) {
    double len = vec_get_length(v);
    if (len == 0) {
        return VEC_ZERO;
    }
    return vec_multiply(1 / len, v);
}