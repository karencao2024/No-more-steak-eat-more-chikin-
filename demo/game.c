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
#include "shape.h"

const vector_t MIN = {0, 0};
const vector_t MAX = {1000, 500};
const vector_t CENTER = {500, 250};

const double GRAVITATIONAL_ACCEL =
    9.8 * 100; // multiply by 20 to account for pixel size

const char *PLAYER_INFO = "player";
const double PLAYER_DEFAULT_SPEED = 150;
const vector_t PLAYER_JUMP_IMPULSE = {.x = 0, .y = 10000};

const color_t COW_COLOR = (color_t){1, 1, 1}; // white
const double COW_WIDTH = 71;
const double COW_HEIGHT = 43;
const double COW_MASS = 50;

const color_t GROUND_COLOR = (color_t){0, 0, 0}; // black
const double GROUND_MASS = 100000;

const char *PLATFORM_TILE_INFO = "tile";
const char *PLATFORM_TOP_INFO = "top";
const color_t PLATFORM_COLOR = (color_t){1, 0, 0}; // red
const double PLATFORM_MASS = 100000;
const double PLATFORM_TILE_DIM = 50;
const double PLATFORMS_PER_SCENE = 5;
const double TILES_PER_PLATFORM = 4;

const char *SPIKES_INFO = "spikes";
const color_t SPIKES_COLOR = (color_t){1, 0, 0}; // red
const double SPIKES_MASS = 10;
const double SPIKES_WIDTH = 100;
const double SPIKES_HEIGHT = 50;

const char *FARMER_INFO = "farmer";
const color_t FARMER_COLOR = (color_t){1, 0, 0}; // red
const double FARMER_MASS = 10;
const double FARMER_WIDTH = 50;
const double FARMER_HEIGHT = 100;

const char *SHOOTING_FARMER_INFO = "shooting";
const color_t SHOOTING_FARMER_COLOR = (color_t){1, 0, 0}; // red
const double SHOOTING_FARMER_MASS = 10;
const double SHOOTING_FARMER_WIDTH = 50;
const double SHOOTING_FARMER_HEIGHT = 100;

const char *BULLET_INFO = "bullet";
const color_t BULLET_COLOR = (color_t){0, 1, 0};
const double BULLET_WIDTH = 5;
const double BULLET_LENGTH = 20;
const double BULLET_MASS = 10;
const vector_t BULLET_VEL = {80, 0};
const double SPAWN_TIME = 2;
const double SHOOTING_THRESHOLD = 100;

const double RESET_BACK = 200;
const vector_t START_POS = {500, MAX.y - COW_HEIGHT / 2};

const color_t FONT_COLOR = (color_t){1, 0, 0};

const size_t NUM_PLATFORMS = 4;

const char *BACKGROUND_PATH = "assets/background_game.png";
const char *COW_RIGHT = "assets/cow_sprite.png";
const char *FARMER_PATH = "assets/farmer.png";
const char *COW_LEFT = "assets/cow_sprite_flipped.png";
const char *BULLET_PATH = "assets/bullet_sprite.png";
const char *FONT_PATH = "assets/font.ttf";
const char *PLATFORM_TILE_PATH = "assets/medium_platform_sprite.png";
const char *PLATFORM_TOP_PATH = "assets/platform_grass_sprite.png";
const char *COW_DUCK = "assets/cow_bent_sprite.png";
const char *SPIKES_PATH =
    "assets/spikes.png"; // https://kairosolo.itch.io/simple-pixel-art-spikes
                         // source of file

struct state {
  body_t *player;
  scene_t *scene;
  bool on_platform;
  double current_height;
  arrow_key_t prev_key_press;
  double time_since_init;
  bool up_pressed;
  bool ducking;
  bool is_dashing;
  int jump_count;
  int dash_points;
  double dash_timer;
  double immobile_timer;
  bool is_ducking;
};

typedef struct platform {
  size_t num_tiles;
  double *tile_heights;
  size_t num_tops;
  double *top_heights;
} platform_t;

platform_t PLATFORMS[] = {
    {.num_tiles = 3,
     .tile_heights = (double[]){100, 100, 150},
     .num_tops = 3,
     .top_heights = (double[]){100, 150, 200}
    },
    {.num_tiles = 0,
     .tile_heights = NULL,
     .num_tops = 3,
     .top_heights = (double[]){150, 150, 150}
    },
    {.num_tiles = 3,
     .tile_heights = (double[]){100, 150, 100},
     .num_tops = 3,
     .top_heights = (double[]){150, 200, 150}
    },
    {.num_tiles = 0,
     .tile_heights = NULL,
     .num_tops = 3,
     .top_heights = (double[]){100, 100, 100}
    }
  };
vector_t vec_unit(vector_t v) {
    double mag = sqrt(v.x * v.x + v.y * v.y);
    if (mag == 0) {
        return (vector_t){0, 0}; 
    }
    return (vector_t){v.x / mag, v.y / mag};
}

void on_key(char key, key_event_type_t type, double held_time, state_t *state) {
  body_t *player = state->player;
  vector_t vel = body_get_velocity(player);
  if (state->immobile_timer > 0){
    return;
  }
  if (type == KEY_PRESSED && type != KEY_RELEASED) {
    switch (key) {
      case LEFT_ARROW:
        if (state->prev_key_press != LEFT_ARROW) {
          asset_remove_body(player);
          asset_make_image_with_body(COW_LEFT, player);
          state->prev_key_press = LEFT_ARROW;
        }
        vel.x = PLAYER_DEFAULT_SPEED * -1;
        break;
      case RIGHT_ARROW:
        if (state->prev_key_press != RIGHT_ARROW) {
          asset_remove_body(player);
          asset_make_image_with_body(COW_RIGHT, player);
          state->prev_key_press = RIGHT_ARROW;
        }
        vel.x = PLAYER_DEFAULT_SPEED;
        break;
      case UP_ARROW:
        if (state->jump_count < 2 && type == KEY_PRESSED) {
          vector_t vel = body_get_velocity(state->player);
          vel.y = 0;
          body_set_velocity(state->player, vel);
          body_add_impulse(state->player, PLAYER_JUMP_IMPULSE);
          state->jump_count++;
          state->on_platform = false;
          state->up_pressed = true;
        }
        break;
      case DOWN_ARROW:
        if (!state->is_ducking){
          asset_remove_body(player);
          asset_make_image_with_body(COW_DUCK, player);
          state->is_ducking = true;
        }
        break;
      case 'd':
        if(state->dash_points > 0 && !state->is_dashing){
          vector_t direction = vec_unit(body_get_velocity(player));
          vector_t dash_velocity = vec_multiply(2.0, direction);
          body_set_velocity(player, dash_velocity);
          state->is_dashing = true;
          state->dash_timer = 1.0;
          state->dash_points--;
        }
        break;
    }
  } else if(type == KEY_RELEASED){
    if (state->prev_key_press == RIGHT_ARROW || state->prev_key_press == LEFT_ARROW) {
      vel.x = 0;
    }
    if (key == DOWN_ARROW && state->is_ducking){
      asset_remove_body(player);
      if (state->prev_key_press == LEFT_ARROW){
        asset_make_image_with_body(COW_LEFT, player);
      }
      else{
        asset_make_image_with_body(COW_RIGHT, player);
      }
      state->is_ducking = false;
    }
    if (state->up_pressed){
      state->up_pressed = false;
    }
  }
  body_set_velocity(player, vel);
}

void apply_gravity(state_t *state) {
  if (!state->on_platform) {
    // vector_t gravity = {.x = 0, .y = -1 * GRAVITATIONAL_ACCEL * COW_MASS};
    // body_add_force(state->player, gravity);
    vector_t vel = body_get_velocity(state->player);
    if(vel.y < 0 || !state->up_pressed){
      vector_t gravity = {.x = 0, .y = -1 * GRAVITATIONAL_ACCEL * COW_MASS};
      body_add_force(state->player, gravity);
    }
  } 
  // else {
  //   vector_t new_center = {.x = body_get_centroid(state->player).x,
  //                          .y = state->current_height};
  //   body_set_centroid(state->player, new_center);
  // }
}

// body1 is the player
void platform_collision_handler(body_t *body1, body_t *body2, vector_t axis,
                                void *aux, double force_const) {
  // if (axis.x == 0 && axis.y == 1) {
  //   body_set_velocity(body1, VEC_ZERO);
  //   vector_t new_centroid = {.x = body_get_centroid(body1).x,
  //                            .y = body_get_centroid(body2).y +
  //                                 PLATFORM_TILE_DIM / 2 + COW_HEIGHT / 2};
  //   body_set_centroid(body1, new_centroid);
  //   state_t *state = (state_t *)aux;
  //   state->on_platform = true;
  //   state->current_height = new_centroid.y;
  // }
  // !! need to implement collision on all other angles

  //improved collision detection
  state_t *state = (state_t *)aux;
  if (axis.y > 0){
    vector_t vel = body_get_velocity(body1);
    vel.y = 0;
    body_set_velocity(body1, vel);
    vector_t new_centroid = {.x = body_get_centroid(body1).x, .y = body_get_centroid(body2).y + PLATFORM_TILE_DIM/2 + COW_HEIGHT/2};
    body_set_centroid(body1, new_centroid);
    state->on_platform = true;
    state->current_height = new_centroid.y;
    state->jump_count = 0;
  }
}

void reset_user(body_t *body1, body_t *body2) {
  vector_t center = body_get_centroid(body2);
  double reset_x = center.x - RESET_BACK;
  double reset_y = center.y;
  vector_t reset_pos = {.x = reset_x, .y = reset_y};
  body_set_centroid(body1, reset_pos);
}

void reset_user_handler(body_t *body1, body_t *body2, vector_t axis, void *aux,
                        double force_const) {
  reset_user(body1, body2);
}

void kills_user_handler(body_t *body1, body_t *body2, vector_t axis, void *aux,
                        double force_const) {
  asset_remove_body(body1);
}

// * OBSTACLES

void make_platform_tile(state_t *state, vector_t upper_left, char *file_path, char *platform_info) {
  vector_t center = {.x = upper_left.x + PLATFORM_TILE_DIM / 2,
                     .y = upper_left.y + PLATFORM_TILE_DIM / 2};
  body_t *platform =
      shape_make_rectangle(PLATFORM_TILE_DIM, PLATFORM_TILE_DIM, PLATFORM_MASS,
                           PLATFORM_COLOR, center, (void *)platform_info);
  scene_add_body(state->scene, platform);
  create_collision(state->scene, state->player, platform,
                   platform_collision_handler, state, 0, NULL);
  asset_make_image_with_body(file_path, platform);
}


void make_spikes(state_t *state, vector_t spikes_center) {
  body_t *spikes =
      shape_make_rectangle(SPIKES_WIDTH, SPIKES_HEIGHT, SPIKES_MASS,
                           SPIKES_COLOR, spikes_center, (void *)SPIKES_INFO);
  scene_add_body(state->scene, spikes);
  create_collision(state->scene, state->player, spikes, reset_user_handler,
                   state, 0, NULL);
  asset_make_image_with_body(SPIKES_PATH, spikes);
}

body_t *make_bullet(state_t *state, vector_t bullet_center) {
  body_t *bullet =
      shape_make_rectangle(BULLET_WIDTH, BULLET_LENGTH, BULLET_MASS,
                           BULLET_COLOR, bullet_center, (void *)BULLET_INFO);
  body_set_velocity(bullet, BULLET_VEL);
  scene_add_body(state->scene, bullet);
  asset_make_image_with_body(BULLET_PATH, bullet);
  return bullet;
}

void make_farmer(state_t *state, vector_t farmer_center) {
  body_t *farmer =
      shape_make_rectangle(FARMER_WIDTH, FARMER_HEIGHT, FARMER_MASS,
                           FARMER_COLOR, farmer_center, (void *)FARMER_INFO);
  scene_add_body(state->scene, farmer);
  create_collision(state->scene, state->player, farmer, kills_user_handler,
                   state, 0, NULL);
  asset_make_image_with_body(FARMER_PATH, farmer);
}

void make_shooting_farmer(state_t *state, vector_t shooting_farmer_center) {
  body_t *shooting_farmer = shape_make_rectangle(
      SHOOTING_FARMER_WIDTH, SHOOTING_FARMER_HEIGHT, SHOOTING_FARMER_MASS,
      SHOOTING_FARMER_COLOR, shooting_farmer_center,
      (void *)SHOOTING_FARMER_INFO);
  scene_add_body(state->scene, shooting_farmer);
  create_collision(state->scene, state->player, shooting_farmer,
                   kills_user_handler, state, 0, NULL);
  asset_make_image_with_body(FARMER_PATH,
                             shooting_farmer); // farmer path for now
}

void shoot_bullet(state_t *state, body_t *shooter) {
  vector_t center = body_get_centroid(shooter);
  vector_t player_center = body_get_centroid(state->player);
  if (fabs(player_center.x - center.x) < SHOOTING_THRESHOLD) {
    body_t *bullet = make_bullet(state, center);
    create_destructive_collision(state->scene, bullet, state->player);
  }
}

void display_clock(state_t *state) {
  char *clock = malloc(sizeof(char) * 32);
  sprintf(clock, "Time Elapsed: %d", (int)(state->time_since_init));
  SDL_Rect *bounding_box = sdl_get_rect(MIN.x, MAX.y, 300, 100);
  asset_make_text(FONT_PATH, *bounding_box, clock, FONT_COLOR);
  free(clock);
}

void generate_platform(state_t *state, double x, size_t index) {
  double x_coord = x;
  platform_t platform = PLATFORMS[index];
  for (size_t i = 0; i < platform.num_tiles; i++) {
    vector_t upper_left = (vector_t){x_coord, platform.tile_heights[i]};
    make_platform_tile(state, upper_left, PLATFORM_TILE_PATH, PLATFORM_TILE_INFO);
    x_coord = x_coord + PLATFORM_TILE_DIM;
  }

  x_coord = x;
  for (size_t i = 0; i < platform.num_tops; i++) {
    vector_t upper_left = (vector_t){x_coord, platform.top_heights[i]};
    make_platform_tile(state, upper_left, PLATFORM_TOP_PATH, PLATFORM_TOP_INFO);
    x_coord = x_coord + PLATFORM_TILE_DIM;
  }

}

void generate_scene(state_t *state) {
  double x = 0;
  for (size_t i = 0; i < PLATFORMS_PER_SCENE; i++) {
    size_t random = (rand() % NUM_PLATFORMS);
    generate_platform(state, x, random);
    x = x + TILES_PER_PLATFORM * PLATFORM_TILE_DIM;
  }
}

// * EMSCRIPTEN
state_t *emscripten_init() {
  srand((unsigned)time(NULL)); //not sure if this code is allowed
  asset_cache_init();
  sdl_init(MIN, MAX);
  state_t *state = malloc(sizeof(state_t));
  state->scene = scene_init();
  state->on_platform = false;
  state->prev_key_press = 0;
  state->time_since_init = 0;
  state->up_pressed = false;

  SDL_Rect window = {.x = MIN.x, .y = MIN.y, .w = MAX.x, .h = MAX.y};
  asset_make_image(BACKGROUND_PATH, window);

  body_t *cow = shape_make_rectangle(
      COW_WIDTH, COW_HEIGHT, COW_MASS, COW_COLOR, START_POS,
      (void *)PLAYER_INFO); // hitbox of cow is rectangle
  state->player = cow;
  scene_add_body(state->scene, cow);
  asset_make_image_with_body(COW_RIGHT, cow);

  // make ground
  for (size_t i = 0; i < MAX.x / PLATFORM_TILE_DIM; i++) {
    vector_t upper_left = {.x = i * PLATFORM_TILE_DIM, .y = PLATFORM_TILE_DIM};
    make_platform_tile(state, upper_left, PLATFORM_TILE_PATH, PLATFORM_TILE_INFO);
  }

  generate_scene(state);

  // vector_t random = {.x = CENTER.x, .y = CENTER.y - 100};
  // make_platform_tile(state, random);
  // test spikes
  // vector_t spike_center = {.x = CENTER.x + 100, .y = 300};
  // make_spikes(state, spike_center);

  // vector_t shooting_farmer_center = {.x = CENTER.x - 450, .y = 300};
  // make_shooting_farmer(state, shooting_farmer_center);

  sdl_on_key((key_handler_t)on_key);
  return state;
}

bool emscripten_main(state_t *state) {
  double dt = time_since_last_tick();
  state->time_since_init += dt;

  sdl_clear();
  display_clock(state);

  state->on_platform = false;

  // Detect platform collision 
  for (size_t i = 0; i < scene_bodies(state->scene); i++) {
    body_t *body = scene_get_body(state->scene, i);
    char *info = (char *)body_get_info(body);
    
    if (strcmp(info, PLATFORM_TILE_INFO) == 0 || 
        strcmp(info, PLATFORM_TOP_INFO) == 0) {
      collision_info_t collision = find_collision(state->player, body);
      
      if (collision.collided && collision.axis.y > 0) {
        state->on_platform = true;
        state->jump_count = 0; 
        vector_t pos = body_get_centroid(state->player);
        pos.y = body_get_centroid(body).y + PLATFORM_TILE_DIM/2 + COW_HEIGHT/2;
        body_set_centroid(state->player, pos);
        
        // Stop vertical movement
        vector_t vel = body_get_velocity(state->player);
        vel.y = 0;
        body_set_velocity(state->player, vel);
      }
    }
  }

  // Apply gravity if not on platform
  if (!state->on_platform) {
    apply_gravity(state);
  }

  // Shoot bullets if cow is near shooter enemies
  for (size_t i = 0; i < scene_bodies(state->scene); i++) {
    body_t *enemy = scene_get_body(state->scene, i);
    if (strcmp(body_get_info(enemy), "shooting") == 0) {
      shoot_bullet(state, enemy);
    }
  }

  scene_tick(state->scene, dt);

  list_t *body_assets = asset_get_asset_list();
  for (size_t i = 0; i < list_size(body_assets); i++) {
    asset_render(list_get(body_assets, i));
  }

  sdl_show();
  return false;
}


void emscripten_free(state_t *state) {
  list_free(asset_get_asset_list());
  scene_free(state->scene);
  asset_cache_destroy();
  free(state);
}
