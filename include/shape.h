#ifndef __SHAPE_H__
#define __SHAPE_H__

#include "body.h"

body_t *shape_make_rectangle(size_t w, size_t h, double mass, color_t color,
                             vector_t center, void *info);

body_t *shape_make_triangle(size_t radius, double mass,
                          color_t color, vector_t center, void *info);

body_t *shape_make_bullet(size_t w, size_t h, double mass, color_t color,
                             vector_t center, void *info);
#endif