#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "asset.h"
#include "asset_cache.h"
#include "collision.h"
#include "forces.h"
#include "sdl_wrapper.h"

const vector_t MIN = {0, 0};
const vector_t MAX = {1000, 500};
const vector_t CENTER = {500, 250};

const double GRAVITATIONAL_ACCEL = 9.8 * 20; // multiply by 20 to account for pixel size

const color_t COW_COLOR = (color_t){1, 1, 1}; // white
const double COW_WIDTH = 671 / 3;
const double COW_HEIGHT = 424 / 3;
const double COW_MASS = 50;

const color_t GROUND_COLOR = (color_t){0, 0, 0}; // black
const double GROUND_HEIGHT = 50;

const vector_t START_POS = {500, MAX.y - COW_HEIGHT / 2};

const char *BACKGROUND_PATH =
    "assets/background.png"; 
const char *COW_PATH = "assets/chick-fil-a-cow.png";

struct state {
  body_t *cow; 
  scene_t *scene;
};

body_t *make_rectangle(size_t w, size_t h, double mass, color_t color, vector_t center) {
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
  body_t *rect = body_init(c, mass, color);
  body_set_centroid(rect, center);
  return rect;
}


void on_key(char key, key_event_type_t type, double held_time, state_t *state) {
  // TODO
  if (type == KEY_PRESSED && type != KEY_RELEASED) {
    switch (key) {
    case LEFT_ARROW:
      break;
    case RIGHT_ARROW:
      break;
    case UP_ARROW:
      break;
    case DOWN_ARROW:
      break;
    }
  }
}

void update_cow(state_t *state) { 
  vector_t gravity = {.x = 0, .y = -1 * GRAVITATIONAL_ACCEL * COW_MASS};
  body_add_force(state->cow, gravity);

}


state_t *emscripten_init() {
  asset_cache_init();
  sdl_init(MIN, MAX);
  state_t *state = malloc(sizeof(state_t));
  state->scene = scene_init();

  SDL_Rect window = {.x = MIN.x, .y = MIN.y, .w = MAX.x, .h = MAX.y};
  asset_make_image(BACKGROUND_PATH, window);  

  body_t *cow = make_rectangle(COW_WIDTH, COW_HEIGHT, COW_MASS, COW_COLOR, START_POS); // hitbox of cow is rectangle
  state->cow = cow;
  scene_add_body(state->scene, cow);
  asset_make_image_with_body(COW_PATH, cow);

  //sdl_on_key((key_handler_t)on_key);
  return state;
}

bool emscripten_main(state_t *state) {
  double dt = time_since_last_tick();

  sdl_clear();

  list_t *body_assets = asset_get_asset_list();
  for (size_t i = 0; i < list_size(body_assets); i++) {
    asset_render(list_get(body_assets, i));
  }

  sdl_show();

  // update everything
  update_cow(state);
  scene_tick(state->scene, dt);

  return false;
}

void emscripten_free(state_t *state) {
  list_free(asset_get_asset_list());
  scene_free(state->scene);
  asset_cache_destroy();
  free(state);
}