#include <SDL2/SDL.h>
#include <SDL2/SDL_mixer.h>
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

#define WAV_PATH "assets/moo_sound_effect.wav"

Mix_Chunk *wave = NULL;

const vector_t MIN = {0, 0};
const vector_t MAX = {1000, 500};
const vector_t CENTER = {500, 250};

const double GRAVITATIONAL_ACCEL =
    9.8 * 100; // multiply by some amount to account for pixel size

const char *PLAYER_INFO = "player";
const char *WIFE_INFO = "wife";
const double PLAYER_DEFAULT_SPEED = 150;
const vector_t PLAYER_JUMP_IMPULSE = {.x = 0, .y = 10000};

const color_t COW_COLOR = (color_t){1, 1, 1}; // white
const double COW_WIDTH = 30;
const double COW_HEIGHT = 30;
const double COW_MASS = 40;

const color_t GROUND_COLOR = (color_t){0, 0, 0}; // black
const double GROUND_MASS = 100000;

const char *PLATFORM_TILE_INFO = "tile";
const char *PLATFORM_TOP_INFO = "top";
const color_t PLATFORM_COLOR = (color_t){1, 0, 0}; // red
const double PLATFORM_MASS = 100000;
const double PLATFORM_TILE_DIM = 30;
const double PLATFORMS_PER_SCENE = 8;
const double TILES_PER_PLATFORM = 4;
const size_t MAX_LAYERS = 5;

const double SPAWN_TIME = 2;
const double SHOOTING_THRESHOLD = 100;
const double SPEAKING_THRESHOLD = 100;

const double RESET_BACK = 50;
const vector_t START_POS = {COW_WIDTH / 2 + 50, MAX.y / 2};
const vector_t WIFE_POS = {MAX.x - 30, PLATFORM_TILE_DIM + COW_HEIGHT / 2};

const color_t FONT_COLOR = (color_t){1, 0, 0};
const SDL_Color SDL_FONT_COLOR = (SDL_Color){0, 0, 0};
const size_t TEXT_SIZE = 16;
const double TEXT_WIDTH = 200;
const double TEXT_HEIGHT = 40;

const size_t NUM_PLATFORMS = 4;

const size_t NUM_OBJECTS = 6;
const double OBSTACLE_PROBABILITY = 0.4;
const size_t BULLET_LEFT_INDEX = 6;
const size_t BULLET_RIGHT_INDEX = 7;
const vector_t BULLET_VEL = (vector_t){80, 0};

const double HEART_WIDTH = 30;
const double HEART_HEIGHT = 30;
const double HEART_SPACING = 5;
const double BAR_WIDTH = 100;
const double BAR_HEIGHT = 35;
const vector_t HEALTH_BAR_POSITION = {10, 450};
const color_t COLOR_WHITE = {1.0, 1.0, 1.0};

const size_t NUM_RANDOM_SCENES = 5;
const size_t NUM_GAME_SCENES = 5;

const size_t NUM_VERTICAL_LEVELS = 4;
const double LEVEL_HEIGHT_SPACING = PLATFORM_TILE_DIM * 3;

const char *BACKGROUND_PATH = "assets/background_game.png";
const char *WIFE_PATH = "assets/cow_sprite_flipped.png";
const char *COW_RIGHT = "assets/cow_sprite.png";
const char *COW_LEFT = "assets/cow_sprite_flipped.png";
const char *COW_RIGHT_HURT = "assets/cow_sprite_hurt.png";
const char *COW_LEFT_HURT = "assets/cow_sprite_flipped_hurt.png";
const char *FONT_PATH = "assets/Roboto-Regular.ttf";
const char *PLATFORM_TILE_PATH = "assets/medium_platform_sprite.png";
const char *PLATFORM_TOP_PATH = "assets/platform_grass_sprite.png";
const char *COW_DUCK = "assets/cow_bent_sprite.png";
const char *HEARTS_PATH = "assets/full_heart_sprite.png";
const char *EMPTY_HEARTS_PATH = "assets/empty_heart_sprite.png";
const char *BAR_HEARTS_PATH = "assets/health_bar_sprite.png";
const char *GAME_OVER_LOSE_BACKGROUND_PATH = "assets/game_over_piskel.png";
const char *GAME_OVER_WIN_BACKGROUND_PATH = "assets/game_over_piskel.png";

typedef enum game_state { PLAYING, GAME_OVER_LOSE, GAME_OVER_WIN } game_state_t;

struct state {
  body_t *player;
  body_t *wife;
  list_t *all_scenes;
  size_t num_scenes;
  scene_t *scene;
  size_t scene_index;

  bool in_zone;

  double time_since_init;

  double min_time;
  bool on_platform;
  double current_height;

  arrow_key_t prev_key_press;
  bool up_pressed;
  int jump_count;
  bool ducking;

  bool is_dashing;
  bool is_ducking;

  int dash_points;
  double dash_timer;
  double time_since_hurt;
  bool is_hurt;

  size_t hearts;

  TTF_Font *font;
  SDL_Rect *rect1;
  SDL_Rect *rect2;

  SDL_Rect *health_bar_rect;
  SDL_Rect *heart_rects[3];
  size_t max_hearts;

  game_state_t current_state;
  SDL_Rect *game_over_rect;

  body_t *heart_bodies[3];
  body_t *game_over_body;
};

typedef struct object {
  char *info;
  color_t color;
  double mass;
  double width;
  double height;
  char *file_path;
  // collision_handler_t handler;
  vector_t velocity;
} object_t;

typedef struct platform {
  size_t num_tiles;
  size_t num_layers;
  double (*tile_heights)[MAX_LAYERS];
  size_t num_tops;
  size_t num_layers_tiles;
  double (*top_heights)[MAX_LAYERS];
} platform_t;

//** PLATFORMS */
platform_t PLATFORMS[] = {
    {
        .num_tiles = 3,
        .num_layers_tiles = 3,
        .tile_heights = NULL,
        .num_tops = 3,
        .num_layers_tiles = 3,
        .top_heights =
            (double[3][MAX_LAYERS]){
                {PLATFORM_TILE_DIM * 1, PLATFORM_TILE_DIM * 4,
                 PLATFORM_TILE_DIM * 7},
                {PLATFORM_TILE_DIM * 1, PLATFORM_TILE_DIM * 4,
                 PLATFORM_TILE_DIM * 7},
                {PLATFORM_TILE_DIM * 1, PLATFORM_TILE_DIM * 4,
                 PLATFORM_TILE_DIM * 7}},
    },
    {
        .num_tiles = 0,
        .num_layers = 1,
        .tile_heights = NULL,
        .num_tops = 3,
        .num_layers_tiles = 1,
        .top_heights = (double[3][MAX_LAYERS]){{PLATFORM_TILE_DIM * 3},
                                               {PLATFORM_TILE_DIM * 3},
                                               {PLATFORM_TILE_DIM * 3}},
    },
    {
        .num_tiles = 3,
        .num_layers = 1,
        .tile_heights = (double[3][MAX_LAYERS]){{PLATFORM_TILE_DIM * 2},
                                                {PLATFORM_TILE_DIM * 3},
                                                {PLATFORM_TILE_DIM * 2}},
        .num_tops = 3,
        .num_layers_tiles = 1,
        .top_heights = (double[3][MAX_LAYERS]){{PLATFORM_TILE_DIM * 3},
                                               {PLATFORM_TILE_DIM * 4},
                                               {PLATFORM_TILE_DIM * 3}},
    },
    {
        .num_tiles = 0,
        .num_layers = 1,
        .tile_heights = NULL,
        .num_tops = 3,
        .num_layers_tiles = 1,
        .top_heights = (double[3][MAX_LAYERS]){{PLATFORM_TILE_DIM * 2},
                                               {PLATFORM_TILE_DIM * 2},
                                               {PLATFORM_TILE_DIM * 2}},
    }};

// platform_t LEVEL_PLATFORMS[NUM_VERTICAL_LEVELS][NUM_PLATFORMS] = {
//   {
//     {.num_tiles = 4, .tile_heights = (double[]){PLATFORM_TILE_DIM * 1,
//     PLATFORM_TILE_DIM * 1, PLATFORM_TILE_DIM * 1, PLATFORM_TILE_DIM * 1},
//     .num_tops = 4, .top_heights = (double[]){PLATFORM_TILE_DIM * 2,
//     PLATFORM_TILE_DIM * 2, PLATFORM_TILE_DIM * 2, PLATFORM_TILE_DIM * 2}},
//     {.num_tiles = 3, .tile_heights = (double[]){PLATFORM_TILE_DIM * 1,
//     PLATFORM_TILE_DIM * 1, PLATFORM_TILE_DIM * 1}, .num_tops = 3,
//     .top_heights = (double[]){PLATFORM_TILE_DIM * 2, PLATFORM_TILE_DIM * 2,
//     PLATFORM_TILE_DIM * 2}},
//     {.num_tiles = 2, .tile_heights = (double[]){PLATFORM_TILE_DIM * 1,
//     PLATFORM_TILE_DIM * 1}, .num_tops = 2, .top_heights =
//     (double[]){PLATFORM_TILE_DIM * 2, PLATFORM_TILE_DIM * 2}},
//     {.num_tiles = 3, .tile_heights = (double[]){PLATFORM_TILE_DIM * 1,
//     PLATFORM_TILE_DIM * 1, PLATFORM_TILE_DIM * 1}, .num_tops = 3,
//     .top_heights = (double[]){PLATFORM_TILE_DIM * 2, PLATFORM_TILE_DIM * 2,
//     PLATFORM_TILE_DIM * 2}}
//   },
//   {
//     {.num_tiles = 3, .tile_heights = (double[]){PLATFORM_TILE_DIM * 4,
//     PLATFORM_TILE_DIM * 4, PLATFORM_TILE_DIM * 4}, .num_tops = 3,
//     .top_heights = (double[]){PLATFORM_TILE_DIM * 5, PLATFORM_TILE_DIM * 5,
//     PLATFORM_TILE_DIM * 5}},
//     {.num_tiles = 2, .tile_heights = (double[]){PLATFORM_TILE_DIM * 4,
//     PLATFORM_TILE_DIM * 4}, .num_tops = 2, .top_heights =
//     (double[]){PLATFORM_TILE_DIM * 5, PLATFORM_TILE_DIM * 5}},
//     {.num_tiles = 4, .tile_heights = (double[]){PLATFORM_TILE_DIM * 4,
//     PLATFORM_TILE_DIM * 4, PLATFORM_TILE_DIM * 4, PLATFORM_TILE_DIM * 4},
//     .num_tops = 4, .top_heights = (double[]){PLATFORM_TILE_DIM * 5,
//     PLATFORM_TILE_DIM * 5, PLATFORM_TILE_DIM * 5, PLATFORM_TILE_DIM * 5}},
//     {.num_tiles = 1, .tile_heights = (double[]){PLATFORM_TILE_DIM * 4},
//     .num_tops = 1, .top_heights = (double[]){PLATFORM_TILE_DIM * 5}}
//   },
//   {
//     {.num_tiles = 2, .tile_heights = (double[]){PLATFORM_TILE_DIM * 7,
//     PLATFORM_TILE_DIM * 7}, .num_tops = 2, .top_heights =
//     (double[]){PLATFORM_TILE_DIM * 8, PLATFORM_TILE_DIM * 8}},
//     {.num_tiles = 1, .tile_heights = (double[]){PLATFORM_TILE_DIM * 7},
//     .num_tops = 1, .top_heights = (double[]){PLATFORM_TILE_DIM * 8}},
//     {.num_tiles = 3, .tile_heights = (double[]){PLATFORM_TILE_DIM * 7,
//     PLATFORM_TILE_DIM * 7, PLATFORM_TILE_DIM * 7}, .num_tops = 3,
//     .top_heights = (double[]){PLATFORM_TILE_DIM * 8, PLATFORM_TILE_DIM * 8,
//     PLATFORM_TILE_DIM * 8}},
//     {.num_tiles = 2, .tile_heights = (double[]){PLATFORM_TILE_DIM * 7,
//     PLATFORM_TILE_DIM * 7}, .num_tops = 2, .top_heights =
//     (double[]){PLATFORM_TILE_DIM * 8, PLATFORM_TILE_DIM * 8}}
//   },
//   {
//     {.num_tiles = 1, .tile_heights = (double[]){PLATFORM_TILE_DIM * 10},
//     .num_tops = 1, .top_heights = (double[]){PLATFORM_TILE_DIM * 11}},
//     {.num_tiles = 2, .tile_heights = (double[]){PLATFORM_TILE_DIM * 10,
//     PLATFORM_TILE_DIM * 10}, .num_tops = 2, .top_heights =
//     (double[]){PLATFORM_TILE_DIM * 11, PLATFORM_TILE_DIM * 11}},
//     {.num_tiles = 1, .tile_heights = (double[]){PLATFORM_TILE_DIM * 10},
//     .num_tops = 1, .top_heights = (double[]){PLATFORM_TILE_DIM * 11}},
//     {.num_tiles = 3, .tile_heights = (double[]){PLATFORM_TILE_DIM * 10,
//     PLATFORM_TILE_DIM * 10, PLATFORM_TILE_DIM * 10}, .num_tops = 3,
//     .top_heights = (double[]){PLATFORM_TILE_DIM * 11, PLATFORM_TILE_DIM * 11,
//     PLATFORM_TILE_DIM * 11}}
//   }
// };

// body1 is the player
void platform_collision_handler(body_t *body1, body_t *body2, vector_t axis,
                                void *aux, double force_const) {
  state_t *state = (state_t *)aux;
  if (axis.y < 0) {
    body_reset_y_vel(body1);
    vector_t new_centroid = {.x = body_get_centroid(body1).x,
                             .y = body_get_centroid(body2).y +
                                  PLATFORM_TILE_DIM / 2 + COW_HEIGHT / 2};
    body_set_centroid(body1, new_centroid); // ! maybe take out these functions
    state->on_platform = true;
    state->current_height = new_centroid.y;
    state->jump_count = 0;
  } else if (axis.y > 0) {
    body_reset_y_vel(body1);
    vector_t new_centroid = {.x = body_get_centroid(body1).x,
                             .y = body_get_centroid(body2).y -
                                  (PLATFORM_TILE_DIM / 2 + COW_HEIGHT / 2)};
    body_set_centroid(body1, new_centroid);

  } else if (axis.x > 0) {
    body_reset_x_vel(body1);
    vector_t new_centroid = {.x = body_get_centroid(body2).x -
                                  (PLATFORM_TILE_DIM / 2 + COW_WIDTH / 2),
                             .y = body_get_centroid(body1).y};
    body_set_centroid(body1, new_centroid);

  } else if (axis.x < 0) {
    body_reset_x_vel(body1);
    vector_t new_centroid = {.x = body_get_centroid(body2).x +
                                  PLATFORM_TILE_DIM / 2 + COW_WIDTH / 2,
                             .y = body_get_centroid(body1).y};
    body_set_centroid(body1, new_centroid);
  }
}

// initialize health bar
void init_health_bar(state_t *state) {
  state->max_hearts = 3;
  state->current_state = PLAYING;
  size_t bar_w = BAR_WIDTH;
  size_t bar_h = BAR_HEIGHT;
  vector_t bar_center = (vector_t){HEALTH_BAR_POSITION.x + bar_w / 2.0,
                                   HEALTH_BAR_POSITION.y + bar_h / 2.0};
  body_t *bar_body = shape_make_rectangle(bar_w, bar_h, INFINITY, COLOR_WHITE,
                                          bar_center, "health bar");
  asset_make_image_with_body(BAR_HEARTS_PATH, bar_body);

  for (size_t i = 0; i < state->max_hearts; i++) {
    size_t heart_w = HEART_WIDTH;
    size_t heart_h = HEART_HEIGHT;
    double x = HEALTH_BAR_POSITION.x + 5 + i * (heart_w + HEART_SPACING);
    double y = HEALTH_BAR_POSITION.y + 2;
    vector_t heart_center = (vector_t){x + heart_w / 2.0, y + heart_h / 2.0};
    body_t *heart_body = shape_make_rectangle(
        heart_w, heart_h, INFINITY, COLOR_WHITE, heart_center, "heart");
    state->heart_bodies[i] = heart_body;
    asset_make_image_with_body(HEARTS_PATH, heart_body);
  }

  // game over body
  vector_t game_over_center = vec_multiply(0.5, vec_add(MIN, MAX));
  size_t game_over_w = MAX.x - MIN.x;
  size_t game_over_h = MAX.y - MIN.y;
  state->game_over_body =
      shape_make_rectangle(game_over_w, game_over_h, INFINITY, COLOR_WHITE,
                           game_over_center, "game over");
}

// render health bar
void render_health_bar(state_t *state) {
  for (size_t i = 0; i < state->max_hearts; i++) {
    const char *path;
    if (i < state->hearts) {
      path = HEARTS_PATH;
    } else {
      path = EMPTY_HEARTS_PATH;
    }
    asset_replace(state->heart_bodies[i], path);
  }
}

// restarts game
void restart_game(state_t *state) {
  state->hearts = 3;
  state->current_state = PLAYING;
  state->time_since_init = 0;
  state->on_platform = false;
  state->jump_count = 0;
  state->up_pressed = false;
  state->is_dashing = false;
  state->is_ducking = false;
  state->dash_points = 0;
  state->dash_timer = 0;

  body_set_centroid(state->player, START_POS);
  body_set_velocity(state->player, (vector_t){0, 0});

  render_health_bar(state);

  // need to change this so that it can clear and regenerate new random scenes
  state->scene = list_get(state->all_scenes, 0);
}

// render game over screen
void render_game_over(state_t *state) {
  asset_make_image_with_body(GAME_OVER_LOSE_BACKGROUND_PATH,
                             state->game_over_body);

  char final_time[64];
  sprintf(final_time, "Final Time: %d seconds", (int)(state->time_since_init));

  SDL_Rect *time_rect = sdl_get_rect(CENTER.x - 100, CENTER.y - 50, 200, 40);
  sdl_render_text(state->font, final_time, SDL_FONT_COLOR, time_rect);

  char game_over_msg[] = "You LOST! Press R to Restart or Q to Quit!";
  SDL_Rect *msg_rect = sdl_get_rect(CENTER.x - 200, CENTER.y, 400, 40);
  sdl_render_text(state->font, game_over_msg, SDL_FONT_COLOR, msg_rect);

  free(time_rect);
  free(msg_rect);
}

void render_game_over_win(state_t *state) {
  asset_make_image_with_body(GAME_OVER_WIN_BACKGROUND_PATH,
                             state->game_over_body);

  char final_time[64];
  sprintf(final_time, "Final Time: %d seconds", (int)(state->time_since_init));

  char min_time[64];
  sprintf(min_time, "Fastest Time: %d seconds", (int)(state->min_time));

  SDL_Rect *time_rect = sdl_get_rect(CENTER.x - 100, CENTER.y - 50, 200, 40);
  sdl_render_text(state->font, final_time, SDL_FONT_COLOR, time_rect);

  SDL_Rect *min_rect = sdl_get_rect(CENTER.x - 100, CENTER.y - 100, 200, 40);
  sdl_render_text(state->font, min_time, SDL_FONT_COLOR, min_rect);

  char game_over_msg[] = "You WON! Press R to Restart or Q to Quit or Reload "
                         "the page for a new setup!";
  SDL_Rect *msg_rect = sdl_get_rect(CENTER.x - 300, CENTER.y, 800, 40);
  sdl_render_text(state->font, game_over_msg, SDL_FONT_COLOR, msg_rect);

  free(time_rect);
  free(msg_rect);
}

void make_platform_tile(state_t *state, scene_t *scene, vector_t upper_left,
                        const char *file_path, const char *platform_info) {
  vector_t center = {.x = upper_left.x + PLATFORM_TILE_DIM / 2,
                     .y = upper_left.y + PLATFORM_TILE_DIM / 2};
  body_t *platform =
      shape_make_rectangle(PLATFORM_TILE_DIM, PLATFORM_TILE_DIM, PLATFORM_MASS,
                           PLATFORM_COLOR, center, (void *)platform_info);
  scene_add_body(scene, platform);
  create_collision(scene, state->player, platform, platform_collision_handler,
                   state, 0, NULL);
  // asset_make_image_with_body(file_path, platform);
}

// makes the ground of the game
void make_ground(state_t *state, scene_t *scene) {
  for (size_t i = 0; i < MAX.x / PLATFORM_TILE_DIM; i++) {
    vector_t upper_left = {.x = i * PLATFORM_TILE_DIM, .y = 0};
    make_platform_tile(state, scene, upper_left, PLATFORM_TILE_PATH,
                       PLATFORM_TILE_INFO);
  }
}

void handle_platform_collisions(body_t *player, scene_t *scene) {
  for (size_t i = 1; i < scene_bodies(scene); i++) {
    body_t *body = scene_get_body(scene, i);
    char *info = (char *)body_get_info(body);
    if (strcmp(info, PLATFORM_TILE_INFO) == 0 ||
        strcmp(info, PLATFORM_TOP_INFO) == 0) {
      collision_info_t collision = find_collision(player, body);
      if (collision.collided) {
        if (collision.axis.x > 0 && body_get_velocity(player).x > 0) {
          body_reset_x_vel(player);
          vector_t new_centroid = {.x = body_get_centroid(body).x -
                                        (PLATFORM_TILE_DIM / 2 + COW_WIDTH / 2),
                                   .y = body_get_centroid(player).y};
          body_set_centroid(player, new_centroid);
        }
        if (collision.axis.x < 0 && body_get_velocity(player).x < 0) {
          body_reset_x_vel(player);
          vector_t new_centroid = {.x = body_get_centroid(body).x +
                                        PLATFORM_TILE_DIM / 2 + COW_WIDTH / 2,
                                   .y = body_get_centroid(player).y};
          body_set_centroid(player, new_centroid);
        }
      }
    }
  }
}

bool check_on_platform(body_t *player, scene_t *scene) {
  for (size_t i = 1; i < scene_bodies(scene); i++) {
    body_t *body = scene_get_body(scene, i);
    char *info = (char *)body_get_info(body);
    if (strcmp(info, PLATFORM_TILE_INFO) == 0 ||
        strcmp(info, PLATFORM_TOP_INFO) == 0) {
      collision_info_t collision = find_collision(player, body);
      if (collision.collided && collision.axis.y < 0) {
        return true;
      }
    }
  }
  return false;
}

//** OBJECTS  */
typedef enum object_type {
  SPIKES,
  STATIONARY_FARMER,
  SHOOTING_FARMER_LEFT,
  SHOOTING_FARMER_RIGHT,
  GRASS,
  MUD,
  BULLET_LEFT,
  BULLET_RIGHT
} object_type_t;

object_t objects[] = {
    {
        .info = "spikes",
        .color = (color_t){1, 0, 0},
        .mass = 10,
        .width = 30,
        .height = 30,
        .file_path = "assets/stake_obstacle_sprite.png",
        //.handler = nothing_handler,
        .velocity = {0, 0},
    },
    {
        .info = "stationary farmer",
        .color = (color_t){1, 0, 0},
        .mass = 10,
        .width = 30,
        .height = 50,
        .file_path = "assets/farmer_stake_sprite_flipped.png",
        //.handler = nothing_handler,
        .velocity = {0, 0},
    },
    {
        .info = "shooting farmer left",
        .color = (color_t){1, 0, 0},
        .mass = 10,
        .width = 30,
        .height = 50,
        .file_path = "assets/farmer_shooting_sprite_flipped.png",
        //.handler = platform_collision_handler,
        .velocity = {0, 0},
    },
    {
        .info = "shooting farmer right",
        .color = (color_t){1, 0, 0},
        .mass = 10,
        .width = 30,
        .height = 50,
        .file_path = "assets/farmer_shooting_sprite.png",
        //.handler = platform_collision_handler,
        .velocity = {0, 0},
    },
    {
        .info = "grass",
        .color = (color_t){1, 0, 0},
        .mass = 10,
        .width = 20,
        .height = 20,
        .file_path = "assets/health_grass_sprite.png",
        //.handler = nothing_handler,
        .velocity = {0, 0},
    },
    {
        .info = "mud",
        .color = (color_t){1, 0, 0},
        .mass = 10,
        .width = 25,
        .height = 10,
        .file_path = "assets/mud_sprite.png",
        .velocity = {0, 0},
    },
    {
        .info = "bullet left",
        .color = (color_t){1, 0, 0},
        .mass = 10,
        .width = 15,
        .height = 10,
        .file_path = "assets/bullet_sprite_flipped.png",
        //.handler = nothing_handler,
        .velocity = {-80, 0},
    },
    {
        .info = "bullet right",
        .color = (color_t){1, 0, 0},
        .mass = 10,
        .width = 15,
        .height = 10,
        .file_path = "assets/bullet_sprite.png",
        //.handler = nothing_handler,
        .velocity = {80, 0},
    }

};

void nothing_handler(body_t *body1, body_t *body2, vector_t axis, void *aux,
                     double force_const) {}

void cow_got_hurt(state_t *state, body_t *player) {
  state->hearts--;
  state->is_hurt = true;
  state->time_since_hurt = 0;
  if (state->prev_key_press == RIGHT_ARROW) {
    asset_replace(player, COW_RIGHT_HURT);
  } else if (state->prev_key_press == LEFT_ARROW) {
    asset_replace(player, COW_LEFT_HURT);
  }
}

// void kills_user_handler(body_t *body1, body_t *body2, vector_t axis, void
// *aux,
//                         double force_const) {
//   state_t *state = (state_t *)aux;
//   if (state->hearts > 0) {
//     state->hearts--;
//     render_health_bar(state);
//     if (state->hearts == 0) {
//       state->current_state = GAME_OVER;
//     }
//   }
// }

// void helps_user_handler(body_t *body1, body_t *body2, vector_t axis, void
// *aux,
//                         double force_const) {
//   state_t *state = (state_t *)aux;
//   if (body_is_removed(body2)) {
//     return;
//   }
//   if (state->hearts < state->max_hearts) {
//     state->hearts++;
//     render_health_bar(state);
//   }
//   body_remove(body2);
// }
void bullet_handler(body_t *body1, body_t *body2, vector_t axis, void *aux,
                    double force_const) {
  state_t *state = (state_t *)aux;

  cow_got_hurt(state, body1);
  body_remove(body2);
}

void grass_handler(body_t *body1, body_t *body2, vector_t axis, void *aux,
                   double force_const) {
  state_t *state = (state_t *)aux;
  if (state->hearts < state->max_hearts) {
    state->hearts++;
  }
  body_remove(body2);
}

// body1 is the player
void shooting_farmer_collision_handler(body_t *body1, body_t *body2,
                                       vector_t axis, void *aux,
                                       double force_const) {
  state_t *state = (state_t *)aux;
  object_t object;
  char *info = body_get_info(body2);
  if (strcmp(info, objects[SHOOTING_FARMER_LEFT].info) == 0) {
    object = objects[SHOOTING_FARMER_LEFT];
  } else {
    object = objects[SHOOTING_FARMER_RIGHT];
  }

  if (axis.y < 0) {
    body_reset_y_vel(body1);
    body_add_impulse(body1, PLAYER_JUMP_IMPULSE);
    vector_t new_centroid = {.x = body_get_centroid(body1).x,
                             .y = body_get_centroid(body2).y +
                                  PLATFORM_TILE_DIM / 2 + COW_HEIGHT / 2};
    body_set_centroid(body1, new_centroid); // ! maybe take out these functions
    state->on_platform = false;
    state->current_height = new_centroid.y;
    state->jump_count = 2;

    body_remove(body2);
  } else if (axis.y > 0) {
    body_reset_y_vel(body1);
    vector_t new_centroid = {.x = body_get_centroid(body1).x,
                             .y = body_get_centroid(body2).y -
                                  (PLATFORM_TILE_DIM / 2 + COW_HEIGHT / 2)};
    body_set_centroid(body1, new_centroid);

  } else if (axis.x > 0) {
    body_reset_x_vel(body1);
    vector_t new_centroid = {.x = body_get_centroid(body2).x -
                                  (PLATFORM_TILE_DIM / 2 + COW_WIDTH / 2),
                             .y = body_get_centroid(body1).y};
    body_set_centroid(body1, new_centroid);

  } else if (axis.x < 0) {
    body_reset_x_vel(body1);
    vector_t new_centroid = {.x = body_get_centroid(body2).x +
                                  PLATFORM_TILE_DIM / 2 + COW_WIDTH / 2,
                             .y = body_get_centroid(body1).y};
    body_set_centroid(body1, new_centroid);
  }
}

// body1 = player
void stationary_farmer_collision_handler(body_t *body1, body_t *body2,
                                         vector_t axis, void *aux,
                                         double force_const) {
  state_t *state = (state_t *)aux;
  object_t object;
  char *info = body_get_info(body2);
  if (strcmp(info, objects[SHOOTING_FARMER_LEFT].info) == 0) {
    object = objects[SHOOTING_FARMER_LEFT];
  } else {
    object = objects[SHOOTING_FARMER_RIGHT];
  }

  if (axis.y < 0) {
    body_reset_y_vel(body1);
    body_add_impulse(body1, PLAYER_JUMP_IMPULSE);
    vector_t new_centroid = {.x = body_get_centroid(body1).x,
                             .y = body_get_centroid(body2).y +
                                  PLATFORM_TILE_DIM / 2 + COW_HEIGHT / 2};
    body_set_centroid(body1, new_centroid); // ! maybe take out these functions
    state->on_platform = false;
    state->current_height = new_centroid.y;
    state->jump_count = 2;

    body_remove(body2);
  } else if (axis.y > 0) {
    body_reset_y_vel(body1);
    vector_t new_centroid = {.x = body_get_centroid(body1).x,
                             .y = body_get_centroid(body2).y -
                                  (PLATFORM_TILE_DIM / 2 + COW_HEIGHT / 2)};
    body_set_centroid(body1, new_centroid);

  } else if (axis.x > 0) {
    body_reset_x_vel(body1);
    cow_got_hurt(state, body1);
    vector_t new_centroid = {.x = body_get_centroid(body2).x -
                                  (PLATFORM_TILE_DIM / 2 + COW_WIDTH / 2),
                             .y = body_get_centroid(body1).y};
    body_set_centroid(body1, new_centroid);

  } else if (axis.x < 0) {
    body_reset_x_vel(body1);
    cow_got_hurt(state, body1);
    vector_t new_centroid = {.x = body_get_centroid(body2).x +
                                  PLATFORM_TILE_DIM / 2 + COW_WIDTH / 2,
                             .y = body_get_centroid(body1).y};
    body_set_centroid(body1, new_centroid);
  }
}
body_t *make_object(state_t *state, scene_t *scene, vector_t object_center,
                    object_type_t obj_idx) {
  object_t object = objects[obj_idx];
  body_t *body =
      shape_make_rectangle(object.width, object.height, object.mass,
                           object.color, object_center, (void *)object.info);
  body_set_velocity(body, object.velocity);
  scene_add_body(scene, body);
  switch (obj_idx) {
  case SPIKES:
    break;
  case STATIONARY_FARMER:
    create_collision(scene, state->player, body,
                     stationary_farmer_collision_handler, state, 0, NULL);

    break;
  case SHOOTING_FARMER_LEFT:
    create_collision(scene, state->player, body,
                     shooting_farmer_collision_handler, state, 0, NULL);
    break;
  case SHOOTING_FARMER_RIGHT:
    create_collision(scene, state->player, body,
                     shooting_farmer_collision_handler, state, 0, NULL);
    break;
  case GRASS:
    create_collision(scene, state->player, body, grass_handler, (void *)state,
                     0, NULL);
    break;
  case BULLET_LEFT:
    for (size_t i = 0; i < scene_bodies(state->scene); i++) {
      body_t *body2 = scene_get_body(state->scene, i);
      char *info = (char *)body_get_info(body2);
      if (strcmp(info, PLATFORM_TILE_INFO) == 0 ||
          strcmp(info, PLATFORM_TOP_INFO) == 0) {
        create_body_destructive_collision(state->scene, body, body2);
      }
    }
    create_collision(scene, state->player, body, bullet_handler, (void *)state,
                     0, NULL);

    break;
  case BULLET_RIGHT:
    for (size_t i = 0; i < scene_bodies(state->scene); i++) {
      body_t *body2 = scene_get_body(state->scene, i);
      char *info = (char *)body_get_info(body2);
      if (strcmp(info, PLATFORM_TILE_INFO) == 0 ||
          strcmp(info, PLATFORM_TOP_INFO) == 0) {
        create_body_destructive_collision(state->scene, body, body2);
      }
    }
    create_collision(scene, state->player, body, bullet_handler, (void *)state,
                     0, NULL);
    break;
  default:
    create_collision(scene, state->player, body, nothing_handler, state, 0,
                     NULL);
    break;
  }

  asset_make_image_with_body(object.file_path, body);
  return body;
}

// farmers shoot bullets when the cow gets in range
void farmer_shoot_bullet(state_t *state) {
  for (size_t i = 0; i < scene_bodies(state->scene); i++) {
    body_t *body = scene_get_body(state->scene, i);
    vector_t center = body_get_centroid(body);
    double distance = center.x - body_get_centroid(state->player).x;
    if (distance < SHOOTING_THRESHOLD && distance >= 0 &&
        strcmp(body_get_info(body), "shooting farmer left") == 0) {
      make_object(state, state->scene, center, BULLET_LEFT);
    } else if (distance > -SHOOTING_THRESHOLD && distance <= 0 &&
               strcmp(body_get_info(body), "shooting farmer right") == 0) {
      make_object(state, state->scene, center, BULLET_RIGHT);
    }
  }
}

// plays sound effect when any farmer is near
bool is_farmer_near(state_t *state) {
  vector_t player_center = body_get_centroid(state->player);
  for (size_t i = 0; i < scene_bodies(state->scene); i++) {
    body_t *body = scene_get_body(state->scene, i);
    vector_t farmer_center = body_get_centroid(body);
    if ((fabs(farmer_center.x - player_center.x) < SPEAKING_THRESHOLD) &&
        (strcmp(body_get_info(body), "stationary farmer") == 0 ||
         strcmp(body_get_info(body), "shooting farmer left") == 0 ||
         strcmp(body_get_info(body), "shooting farmer right") == 0)) {
      return true;
    }
  }
  return false;
}

//** STAGE GENERATION */
// generates a setup of tiles that make a platform
void generate_platform(state_t *state, scene_t *scene, double x, size_t index) {
  double x_coord = x;
  platform_t platform = PLATFORMS[index];
  for (size_t i = 0; i < platform.num_tiles; i++) {
    for (size_t j = 0; j < platform.num_layers; j++) {
      vector_t upper_left = (vector_t){x_coord, platform.tile_heights[i][j]};
      make_platform_tile(state, scene, upper_left, PLATFORM_TILE_PATH,
                         PLATFORM_TILE_INFO);
    }
    x_coord = x_coord + PLATFORM_TILE_DIM;
  }

  x_coord = x;
  for (size_t i = 0; i < platform.num_tops; i++) {
    for (size_t j = 0; j < platform.num_layers_tiles; j++) {
      vector_t upper_left = (vector_t){x_coord, platform.top_heights[i][j]};
      make_platform_tile(state, scene, upper_left, PLATFORM_TOP_PATH,
                         PLATFORM_TOP_INFO);
    }
    x_coord = x_coord + PLATFORM_TILE_DIM;
  }
}

// generates the scene with random placement of platforms
scene_t *generate_scene(state_t *state) {
  scene_t *game_scene = scene_init();
  make_ground(state, game_scene);
  double x = 0;
  for (size_t i = 0; i < PLATFORMS_PER_SCENE; i++) {
    size_t random = (rand() % NUM_PLATFORMS);
    generate_platform(state, game_scene, x, random);
    x = x + TILES_PER_PLATFORM * PLATFORM_TILE_DIM;
  }
  return game_scene;
  //   double scene_width = TILES_PER_PLATFORM * PLATFORM_TILE_DIM *
  //   PLATFORMS_PER_SCENE; double platform_spacing = scene_width /
  //   PLATFORMS_PER_SCENE; for (size_t level = 0; level < NUM_VERTICAL_LEVELS;
  //   level++){
  //     double x = 0;
  //     for (size_t i = 0; i < PLATFORMS_PER_SCENE; i++){
  //       size_t platform_index;
  //       if (level == 0){
  //         int platform_index;
  //         if (rand() % 2 == 0){
  //           platform_index = 0;
  //         }
  //         else{
  //           platform_index = 1;
  //         }
  //       }
  //       else if(level == 1){
  //         platform_index = rand() % NUM_PLATFORMS;
  //       }
  //       else{
  //         int platform_index;
  //         if (rand() % 2 == 0){
  //           platform_index = 1;
  //         }
  //         else{
  //           platform_index = 3;
  //         }
  //       }
  //       generate_platform_at_level(state, game_scene, x, level,
  //       platform_index); x += platform_spacing;
  //     }
  //   }
  //   return game_scene;
  // }

  // void generate_platform_at_level(state_t *state, scene_t *scene, double x,
  // size_t level, size_t platform_index){
  //   if (level >= NUM_VERTICAL_LEVELS || platform_index >= NUM_PLATFORMS){
  //     return;
  //   }
  //   double x_coord = x;
  //   platform_t platform = LEVEL_PLATFORMS[level][platform_index];

  //   for (size_t i = 0; i < platform.num_tiles; i++){
  //     vector_t upper_left = (vector_t){x_coord, platform.tile_heights[i]};
  //     make_platform_tile(state, scene, upper_left, PLATFORM_TILE_PATH,
  //     PLATFORM_TILE_INFO); x_coord += PLATFORM_TILE_DIM;
  //   }
  //   x_coord = x;
  //   for (size_t i = 0; i < platform.num_tops; i++){
  //     vector_t upper_left = (vector_t){x_coord, platform.top_heights[i]};
  //     make_platform_tile(state, scene, upper_left, PLATFORM_TOP_PATH,
  //     PLATFORM_TOP_INFO); x_coord += PLATFORM_TILE_DIM;
  //   }
}

void load_platform_assets(scene_t *scene) {
  for (size_t i = 0; i < scene_bodies(scene); i++) {
    body_t *body = scene_get_body(scene, i);
    if (strcmp(body_get_info(body), "top") == 0) {
      asset_make_image_with_body(PLATFORM_TOP_PATH, body);
    } else if (strcmp(body_get_info(body), "tile") == 0) {
      asset_make_image_with_body(PLATFORM_TILE_PATH, body);
    }
  }
}

// generates random obstacles on top of the platforms
void generate_objects(state_t *state, scene_t *scene, double probability) {
  for (size_t i = 0; i < scene_bodies(scene); i = i + 2) {
    body_t *body = scene_get_body(scene, i);
    if (strcmp(body_get_info(body), "top") == 0) {
      double random = (double)rand() / RAND_MAX;
      vector_t center = body_get_centroid(body);
      if (random < probability && center.x > PLATFORM_TILE_DIM * 4) {
        int index = rand() % (NUM_OBJECTS);
        vector_t object_center = {center.x, center.y + PLATFORM_TILE_DIM / 2 +
                                                objects[index].height / 2};
        body_t *body = make_object(state, scene, object_center, index);
      }
    }
  }
}

list_t *generate_random_scenes(state_t *state) {
  list_t *all_scenes = list_init(
      NUM_RANDOM_SCENES, NULL); // should it be NULL? also make 5 a constant
  for (size_t i = 0; i < NUM_RANDOM_SCENES; i++) {
    scene_t *scene = generate_scene(state);
    list_add(all_scenes, scene);
  }
  return all_scenes;
}

//** KEY HANDLING */
void on_key(char key, key_event_type_t type, double held_time, state_t *state) {
  // game over keys
  if (state->current_state == GAME_OVER_LOSE ||
      state->current_state == GAME_OVER_WIN) {
    if (type == KEY_PRESSED) {
      switch (key) {
      case 'r':
      case 'R':
        restart_game(state);
        break;
      case 'q':
      case 'Q':
        exit(0);
        break;
      }
    }
    return;
  }
  body_t *player = state->player;
  vector_t vel = body_get_velocity(player);
  if (state->is_hurt) {
    return;
  }
  if (type == KEY_PRESSED && type != KEY_RELEASED) {
    switch (key) {
    case LEFT_ARROW:
      if (state->prev_key_press != LEFT_ARROW) {
        asset_replace(player, COW_LEFT);
        state->prev_key_press = LEFT_ARROW;
      }
      vel.x = PLAYER_DEFAULT_SPEED * -1;
      break;
    case RIGHT_ARROW:
      if (state->prev_key_press != RIGHT_ARROW) {
        asset_replace(player, COW_RIGHT);
        state->prev_key_press = RIGHT_ARROW;
      }
      vel.x = PLAYER_DEFAULT_SPEED;
      break;
    case UP_ARROW:
      if (!state->up_pressed && state->jump_count < 2) {
        body_reset_y_vel(player);
        body_add_impulse(player, PLAYER_JUMP_IMPULSE);
        state->on_platform = false;
        state->up_pressed = true;
      }
      break;
    case DOWN_ARROW:
      if (!state->is_ducking) {
        asset_replace(player, COW_DUCK);
        state->is_ducking = true;
      }
      break;
    case 'd':
      if (state->dash_points > 0 && !state->is_dashing) {
        vector_t direction = vec_get_unit(body_get_velocity(player));
        vector_t dash_velocity = vec_multiply(2.0, direction);
        body_set_velocity(player, dash_velocity);
        state->is_dashing = true;
        state->dash_timer = 1.0;
        state->dash_points--;
      }
      break;
    }
  } else if (type == KEY_RELEASED) {
    if (key == RIGHT_ARROW || key == LEFT_ARROW) {
      vel.x = 0;
    }
    if (key == DOWN_ARROW && state->is_ducking) {
      if (state->prev_key_press == LEFT_ARROW) {
        asset_replace(player, COW_LEFT);
      } else {
        asset_replace(player, COW_RIGHT);
      }
      state->is_ducking = false;
    }
    if (key == UP_ARROW) {
      state->jump_count++;
      state->up_pressed = false;
    }
  }
  body_set_velocity(player, vel);
}

// * EMSCRIPTEN
state_t *emscripten_init() {
  srand((unsigned)time(NULL)); // not sure if this code is allowed
  asset_cache_init();
  sdl_init(MIN, MAX);
  TTF_Init();
  SDL_Init(SDL_INIT_AUDIO);
  Mix_OpenAudio(22050, MIX_DEFAULT_FORMAT, 2, 4096);
  wave = Mix_LoadWAV(WAV_PATH);
  state_t *state = malloc(sizeof(state_t));
  state->on_platform = false;
  state->prev_key_press = RIGHT_ARROW;
  state->time_since_init = 0;
  state->up_pressed = false;
  state->jump_count = 0;
  state->hearts = 3;
  state->is_hurt = false;
  state->time_since_hurt = 0;
  state->in_zone = false;
  state->min_time = __DBL_MAX__;

  SDL_Rect window = {.x = MIN.x, .y = MIN.y, .w = MAX.x, .h = MAX.y};
  body_t *background = shape_make_rectangle(MAX.x, MAX.y, 10, PLATFORM_COLOR,
                                            CENTER, "background");
  asset_make_image_with_body(BACKGROUND_PATH, background);

  body_t *cow = shape_make_rectangle(COW_WIDTH, COW_HEIGHT, COW_MASS, COW_COLOR,
                                     START_POS, (void *)PLAYER_INFO);
  body_t *wife = shape_make_rectangle(COW_WIDTH, COW_HEIGHT, COW_MASS,
                                      COW_COLOR, WIFE_POS, (void *)WIFE_INFO);
  state->player = cow;
  state->wife = wife;
  state->all_scenes = generate_random_scenes(state);
  state->scene = list_get(state->all_scenes, 0);
  state->num_scenes = (rand() % NUM_GAME_SCENES) + 1;
  printf("num scenes %d \n", state->num_scenes);
  state->scene_index = 1;

  scene_add_body(state->scene, cow);
  asset_make_image_with_body(COW_RIGHT, cow);
  asset_make_image_with_body(WIFE_PATH, wife);
  load_platform_assets(state->scene);
  generate_objects(state, state->scene, OBSTACLE_PROBABILITY);

  // make_ground(state);
  // generate_scene(state);

  state->font = TTF_OpenFont(FONT_PATH, TEXT_SIZE);
  state->rect1 = sdl_get_rect(MIN.x, MIN.y + 50, TEXT_WIDTH, TEXT_HEIGHT);
  init_health_bar(state);
  // test spikes
  // vector_t spike_center = {.x = CENTER.x + 100, .y = 300};
  // make_spikes(state, spike_center);

  // vector_t shooting_farmer_center = {.x = CENTER.x - 450, .y =
  // PLATFORM_TILE_DIM + objects[2].height / 2}; make_object(state,
  // shooting_farmer_center, SHOOTING_FARMER_RIGHT);

  sdl_on_key((key_handler_t)on_key);
  return state;
}

// applies gravity to player only if not on platform
void apply_gravity(state_t *state) {
  if (!state->on_platform) {
    vector_t gravity = {.x = 0, .y = -1 * GRAVITATIONAL_ACCEL * COW_MASS};
    body_add_force(state->player, gravity);
  } else {
    vector_t new_center = {.x = body_get_centroid(state->player).x,
                           .y = state->current_height};
    body_set_centroid(state->player, new_center);
    body_reset_y_vel(state->player);
  }
}

bool emscripten_main(state_t *state) {
  double dt = time_since_last_tick();

  sdl_clear();

  // playing the sound effect when the farmer is near
  bool state_now = is_farmer_near(state);
  if (state_now && !(state->in_zone)) {
    Mix_HaltChannel(-1);
    Mix_PlayChannel(-1, wave, 0);
  }
  state->in_zone = state_now;

  if (state->hearts == 0) {
    state->current_state = GAME_OVER_LOSE;
  }

  // handles game over lose state
  if (state->current_state == GAME_OVER_LOSE) {
    if (state->prev_key_press == RIGHT_ARROW) {
      asset_replace(state->player, COW_RIGHT);
    } else if (state->prev_key_press == LEFT_ARROW) {
      asset_replace(state->player, COW_LEFT);
    }
    render_game_over(state);
    sdl_show();
    return false;
  }

  if (state->is_hurt) {
    state->time_since_hurt += dt;
    if (floor(state->time_since_hurt * 10) == 6) {
      if (state->prev_key_press == RIGHT_ARROW) {
        asset_replace(state->player, COW_RIGHT);
      } else if (state->prev_key_press == LEFT_ARROW) {
        asset_replace(state->player, COW_LEFT);
      }

      state->is_hurt = false;
    }
  }

  // check if cow fell off platform
  if (state->on_platform == true) {
    if (!check_on_platform(state->player, state->scene)) {
      state->on_platform = false;
    }
  }
  handle_platform_collisions(state->player, state->scene);
  apply_gravity(state);

  if (fmod(state->time_since_init, SPAWN_TIME) < dt) {
    farmer_shoot_bullet(state);
  }

  // add the wife cow to the last scene
  if ((state->scene_index) == state->num_scenes) {
    scene_add_body(state->scene, state->wife);
    if (find_collision(state->player, state->wife).collided) {
      state->current_state = GAME_OVER_WIN;
      if (state->time_since_init < state->min_time) {
        state->min_time = state->time_since_init;
      }
    }
  }

  if (state->current_state == GAME_OVER_WIN) {
    if (state->prev_key_press == RIGHT_ARROW) {
      asset_replace(state->player, COW_RIGHT);
    } else if (state->prev_key_press == LEFT_ARROW) {
      asset_replace(state->player, COW_LEFT);
    }
    render_game_over_win(state);
    sdl_show();
    return false;
  }

  // changes scene when cow hits the right edge of the screen
  if (body_get_centroid(state->player).x > MAX.x) {
    if (state->scene_index < state->num_scenes) {
      state->scene = list_get(state->all_scenes, state->scene_index);
      scene_add_body(state->scene, state->player);
      load_platform_assets(state->scene);
      generate_objects(state, state->scene, OBSTACLE_PROBABILITY);
      state->on_platform = true;
      body_set_centroid(state->player,
                        (vector_t){MIN.x, body_get_centroid(state->player).y});
      handle_platform_collisions(state->player, state->scene);
      state->scene_index++;
    }
  }

  render_health_bar(state);

  if (state->current_state == GAME_OVER_LOSE) {
    render_game_over(state);
  } else if (state->current_state == GAME_OVER_WIN) {
    render_game_over_win(state);
  }

  list_t *assets = asset_get_asset_list();
  for (size_t i = 0; i < list_size(assets); i++) {
    asset_t *asset = list_get(assets, i);
    body_t *asset_body = asset_get_body(asset);
    if (body_is_removed(asset_body)) {
      continue;
    }
    char *info = (char *)body_get_info(asset_body);
    bool in_scene = false;
    for (size_t j = 0; j < scene_bodies(state->scene); j++) {
      if (strcmp(info, "background") == 0 || strcmp(info, "health bar") == 0 ||
          strcmp(info, "heart") == 0 ||
          (strcmp(info, "game over") == 0 &&
           state->current_state == GAME_OVER_LOSE)) {
        in_scene = true;
      } else if (scene_get_body(state->scene, j) == asset_body) {
        in_scene = true;
        break;
      }
    }
    if (in_scene) {
      asset_render(asset);
    }
  }

  // rendering the clock on the screen (need to use sdl_render bc otherwise will
  // add a lot of text assets and can't reset asset list because of other
  // assets)
  char clock[32];
  sprintf(clock, "Time Elapsed: %d", (int)(state->time_since_init));
  sdl_render_text(state->font, clock, SDL_FONT_COLOR, state->rect1);

  // health bar
  render_health_bar(state);

  sdl_show();
  scene_tick(state->scene, dt);
  state->time_since_init += dt;
  return false;
}

void emscripten_free(state_t *state) {
  if (state->health_bar_rect) {
    free(state->health_bar_rect);
  }
  for (size_t i = 0; i < state->max_hearts; i++) {
    if (state->heart_rects[i]) {
      free(state->heart_rects[i]);
    }
  }
  if (state->game_over_rect) {
    free(state->game_over_rect);
  }
  list_free(asset_get_asset_list());
  scene_free(state->scene);
  asset_cache_destroy();
  free(state);
}