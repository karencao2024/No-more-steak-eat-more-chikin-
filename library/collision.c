#include "collision.h"
#include "body.h"

#include <assert.h>
#include <math.h>
#include <stdlib.h>

/**
 * Returns a list of vectors representing the edges of a shape.
 *
 * @param shape the list of vectors representing the vertices of a shape
 * @return a list of vectors representing the edges of the shape
 */
static list_t *get_edges(list_t *shape) {
  list_t *edges = list_init(list_size(shape), free);

  for (size_t i = 0; i < list_size(shape); i++) {
    vector_t *vec = malloc(sizeof(vector_t));
    assert(vec);
    *vec =
        vec_subtract(*(vector_t *)list_get(shape, i % list_size(shape)),
                     *(vector_t *)list_get(shape, (i + 1) % list_size(shape)));
    list_add(edges, vec);
  }

  return edges;
}

/**
 * Returns a vector containing the maximum and minimum length projections given
 * a unit axis and shape.
 *
 * @param shape the list of vectors representing the vertices of a shape
 * @param unit_axis the unit axis to project eeach vertex on
 * @return a vector in the form (max, min) where `max` is the maximum projection
 * length and `min` is the minimum projection length.
 */
static vector_t get_max_min_projections(list_t *shape, vector_t unit_axis) {
  double min = __DBL_MAX__;
  double max = -1 * __DBL_MAX__;

  for (size_t i = 0; i < list_size(shape); i++) {
    vector_t vertex = *(vector_t *)list_get(shape, i);
    double proj = vec_dot(vertex, unit_axis);
    if (proj < min) {
      min = proj;
    }
    if (proj > max) {
      max = proj;
    }
  }

  vector_t out = {.x = max, .y = min};
  return out;
}

/**
 * Determines whether two convex polygons intersect.
 * The polygons are given as lists of vertices in counterclockwise order.
 * There is an edge between each pair of consecutive vertices,
 * and one between the first vertex and the last vertex.
 *
 * @param shape1 the first shape
 * @param shape2 the second shape
 * @return whether the shapes are colliding
 */
static collision_info_t compare_collision(list_t *shape1, list_t *shape2,
                                          double *min_overlap) {
  list_t *edges1 = get_edges(shape1);
  vector_t min_overlap_axis;

  for (size_t i = 0; i < list_size(edges1); i++) {
    vector_t *edge = (vector_t *)list_get(edges1, i);

    vector_t proj_axis = {.x = edge->y, .y = edge->x * -1.0};
    vector_t unit_axis =
        vec_multiply(1.0 / vec_get_length(proj_axis), proj_axis);

    vector_t shape1_projs = get_max_min_projections(shape1, unit_axis);
    vector_t shape2_projs = get_max_min_projections(shape2, unit_axis);
    double shape1_max = shape1_projs.x;
    double shape1_min = shape1_projs.y;
    double shape2_max = shape2_projs.x;
    double shape2_min = shape2_projs.y;

    if (shape1_min >= shape2_max || shape2_min >= shape1_max) {
      list_free(edges1);
      collision_info_t info = {.collided = false, .axis = VEC_ZERO};
      return info;
    }

    // calculate the overlap
    double overlap;
    if (shape1_min >= shape2_min && shape1_max >= shape2_max) {
      overlap = fabs(shape2_max - shape1_min);
    } else if (shape1_min <= shape2_min && shape1_max <= shape2_max) {
      overlap = fabs(shape1_max - shape2_min);
    } else if (shape1_min <= shape2_min && shape1_max >= shape2_max) {
      overlap = fabs(shape2_max - shape2_min);
    } else {
      overlap = fabs(shape1_max - shape1_min);
    }
    if (overlap < *min_overlap) {
      *min_overlap = overlap;
      min_overlap_axis = unit_axis;
    }
  }

  list_free(edges1);
  collision_info_t info = {.collided = true, .axis = min_overlap_axis};
  return info;
}

collision_info_t find_collision(body_t *body1, body_t *body2) {
  list_t *shape1 = body_get_shape(body1);
  list_t *shape2 = body_get_shape(body2);

  double c1_overlap = __DBL_MAX__;
  double c2_overlap = __DBL_MAX__;

  collision_info_t collision1 = compare_collision(shape1, shape2, &c1_overlap);
  collision_info_t collision2 = compare_collision(shape2, shape1, &c2_overlap);

  list_free(shape1);
  list_free(shape2);

  if (!collision1.collided) {
    return collision1;
  }

  if (!collision2.collided) {
    return collision2;
  }

  vector_t one_to_two =
      vec_subtract(body_get_centroid(body2), body_get_centroid(body1));

  if (c1_overlap < c2_overlap) {
    double dot = vec_dot(one_to_two, collision1.axis);
    if (dot < 0) {
      collision1.axis = vec_negate(collision1.axis);
    }
    return collision1;
  }
  double dot = vec_dot(one_to_two, collision2.axis);
  if (dot < 0) {
    collision2.axis = vec_negate(collision2.axis);
  }
  return collision2;
}
