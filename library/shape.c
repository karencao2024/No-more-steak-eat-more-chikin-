#include <stdlib.h>

#include "shape.h"

body_t *shape_make_rectangle(size_t w, size_t h, double mass, color_t color,
                             vector_t center, void *info) {
  list_t *c = list_init(4, free);
  vector_t *v1 = malloc(sizeof(vector_t));
  *v1 = (vector_t){0, 0};
  list_add(c, v1);

  vector_t *v2 = malloc(sizeof(vector_t));
  *v2 = (vector_t){w, 0};
  list_add(c, v2);

  vector_t *v3 = malloc(sizeof(vector_t));
  *v3 = (vector_t){w, h};
  list_add(c, v3);

  vector_t *v4 = malloc(sizeof(vector_t));
  *v4 = (vector_t){0, h};
  list_add(c, v4);

  body_t *rect;
  if (info == NULL) {
    rect = body_init(c, mass, color);
  } else {
    rect = body_init_with_info(c, mass, color, info, NULL);
  }

  body_set_centroid(rect, center);
  return rect;
}

body_t *shape_make_triangle(size_t radius, double mass, color_t color,
                            vector_t center, void *info) {
  list_t *c = list_init(3, free);
  vector_t *v1 = malloc(sizeof(vector_t));
  *v1 = (vector_t){0, 0};
  list_add(c, v1);

  vector_t *v2 = malloc(sizeof(vector_t));
  *v2 = (vector_t){radius, 0};
  list_add(c, v2);

  vector_t *v3 = malloc(sizeof(vector_t));
  *v3 = (vector_t){radius * 0.5, radius};
  list_add(c, v3);

  body_t *rect;
  if (info == NULL) {
    rect = body_init(c, mass, color);
  } else {
    rect = body_init_with_info(c, mass, color, info, free);
  }

  body_set_centroid(rect, center);
  return rect;
}

body_t *shape_make_bullet(size_t width, size_t length, double mass,
                          color_t color, vector_t center, void *info) {
  vector_t offsets[] = {{-1, 1}, {1, 1}, {1, -1}, {-1, -1}};
  list_t *points = list_init(4, free);

  for (size_t i = 0; i < 4; i++) {
    vector_t *v = malloc(sizeof(vector_t));
    *v = (vector_t){center.x + offsets[i].x * width / 2,
                    center.y + offsets[i].y * length / 2};
    list_add(points, v);
  }
  return body_init_with_info(points, mass, color, (void *)info, NULL);
}
