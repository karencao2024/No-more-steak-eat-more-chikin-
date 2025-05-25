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

const vector_t START_POS = {500, 30};

const color_t COW_COLOR = (color_t){1, 1, 1}; // white
const double COW_WIDTH = 30;
const double COW_HEIGHT = 15;

const char *BACKGROUND_PATH =
    "assets/background.png"; // ! add background, will replace with parallax
const char *COW_PATH = "assets/chick-fil-a-cow.png";

struct state {
  // TODO
  body_t *cow; // ? might need to store another body_t in the state to switch
               // when ducking?
  scene_t *scene;
};

body_t *make_rectangle(double w, double h, double mass, color_t color,
                       vector_t center) {
  list_t *rect = list_init(4, free);
  vector_t *v1 = malloc(sizeof(vector_t));
  *v1 = (vector_t){0, 0};
  list_add(rect, v1);

  vector_t *v2 = malloc(sizeof(vector_t));
  *v2 = (vector_t){w, 0};
  list_add(rect, v2);

  vector_t *v3 = malloc(sizeof(vector_t));
  *v3 = (vector_t){w, h};
  list_add(rect, v3);

  vector_t *v4 = malloc(sizeof(vector_t));
  *v4 = (vector_t){0, h};
  list_add(rect, v4);
  body_t *body = body_init(rect, mass, color); // abstract out color
  body_set_centroid(body, center);
  return body;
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

state_t *emscripten_init() {

  asset_cache_init();
  sdl_init(MIN, MAX);
  state_t *state = malloc(sizeof(state_t));
  state->scene = scene_init();

  body_t *cow = make_rectangle(COW_WIDTH, COW_HEIGHT, 1, COW_COLOR, START_POS);
  state->cow = cow;
  scene_add_body(state->scene, cow);
  asset_make_image_with_body(COW_PATH, cow);

  SDL_Rect window = {.x = MIN.x, .y = MIN.y, .w = MAX.x, .h = MAX.y};
  asset_make_image(BACKGROUND_PATH, window);

  // sdl_on_key((key_handler_t)on_key);
  return state;
}

bool emscripten_main(state_t *state) {
  double dt = time_since_last_tick();
  sdl_clear();

  list_t *body_assets = asset_get_asset_list();
  for (size_t i = 0; i < list_size(body_assets); i++) {
    asset_render(list_get(body_assets, i));
  }
  asset_render(list_get(body_assets, 0));

  sdl_show();

  return false;
}

void emscripten_free(state_t *state) {
  list_free(asset_get_asset_list());
  scene_free(state->scene);
  asset_cache_destroy();
  free(state);
}