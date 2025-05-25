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

struct state {
// TODO 
};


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
// TODO
  sdl_on_key((key_handler_t)on_key);
  return state;
}

bool emscripten_main(state_t *state) {
  double dt = time_since_last_tick();
// TODO
  return false;
}

void emscripten_free(state_t *state) {
    // TODO
 free(state);
}