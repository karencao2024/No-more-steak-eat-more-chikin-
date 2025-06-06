#include "body.h"

void body_reset_x_vel(body_t *body) {
  vector_t old = body_get_velocity(body);
  vector_t new = {.x = 0, .y = old.y};
  body_set_velocity(body, new);    
}

void body_reset_y_vel(body_t *body) {
  vector_t old = body_get_velocity(body);
  vector_t new = {.x = old.x, .y = 0};
  body_set_velocity(body, new);    
}