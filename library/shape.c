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
    rect = body_init_with_info(c, mass, color, info, free);
  }

  body_set_centroid(rect, center);
  return rect;
}

body_t *shape_make_spikes(size_t num_spikes, size_t radius, double mass,
                          color_t color, vector_t center, void *info) {
  size_t x = 0;
  list_t *c = list_init(3 * num_spikes, free);
  for (size_t i = 0; i < num_spikes; i++) {
    vector_t *v1 = malloc(sizeof(vector_t));
    *v1 = (vector_t){x, 0};
    list_add(c, v1);

    vector_t *v2 = malloc(sizeof(vector_t));
    *v2 = (vector_t){x + radius, 0};
    list_add(c, v2);

    vector_t *v3 = malloc(sizeof(vector_t));
    *v3 = (vector_t){x + radius / 2, radius};
    list_add(c, v3);
    x = x + radius;
  }

  body_t *rect;
  if (info == NULL) {
    rect = body_init(c, mass, color);
  } else {
    rect = body_init_with_info(c, mass, color, info, free);
  }

  body_set_centroid(rect, center);
  return rect;
}
