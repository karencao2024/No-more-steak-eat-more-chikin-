#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>
#include <assert.h>

#include "asset.h"
#include "asset_cache.h"
#include "color.h"
#include "sdl_wrapper.h"

static list_t *ASSET_LIST = NULL;
const size_t INIT_CAPACITY = 5;

typedef struct asset {
  asset_type_t type;
  SDL_Rect bounding_box;
} asset_t;

typedef struct text_asset {
  asset_t base;
  TTF_Font *font;
  const char *text;
  color_t color;
} text_asset_t;

typedef struct image_asset {
  asset_t base;
  SDL_Texture *texture;
  body_t *body;
} image_asset_t;

/**
 * Allocates memory for an asset with the given parameters.
 *
 * @param ty the type of the asset
 * @param bounding_box the bounding box containing the location and dimensions
 * of the asset when it is rendered
 * @return a pointer to the newly allocated asset
 */
static asset_t *asset_init(asset_type_t ty, SDL_Rect bounding_box) {
  // This is a fancy way of malloc'ing space for an `image_asset_t` if `ty` is
  // ASSET_IMAGE, and `text_asset_t` otherwise.
  if (ASSET_LIST == NULL) {
    ASSET_LIST = list_init(INIT_CAPACITY, (free_func_t)asset_destroy);
  }
  asset_t *new =
      malloc(ty == ASSET_IMAGE ? sizeof(image_asset_t) : sizeof(text_asset_t));
  assert(new);
  new->type = ty;
  new->bounding_box = bounding_box;
  return new;
}

void asset_make_image_with_body(const char *filepath, body_t *body) {
  SDL_Rect box = {.x = 0, .y = 0, .w = 0, .h = 0};
  asset_t *asset = asset_init(ASSET_IMAGE, box);
  image_asset_t *im_asset = (image_asset_t *)asset;
  im_asset->body = body;
  SDL_Texture *texture =
      (SDL_Texture *)asset_cache_obj_get_or_create(ASSET_IMAGE, filepath);
  im_asset->texture = texture;

  list_add(ASSET_LIST, asset);
}

void asset_make_image(const char *filepath, SDL_Rect bounding_box) {
  asset_t *asset = asset_init(ASSET_IMAGE, bounding_box);
  image_asset_t *im_asset = (image_asset_t *)asset;
  im_asset->body = NULL;

  SDL_Texture *texture =
      (SDL_Texture *)asset_cache_obj_get_or_create(ASSET_IMAGE, filepath);
  im_asset->texture = texture;

  list_add(ASSET_LIST, asset);
}

void asset_make_text(const char *filepath, SDL_Rect bounding_box,
                     const char *text, color_t color) {
  asset_t *asset = asset_init(ASSET_TEXT, bounding_box);
  text_asset_t *text_asset = (text_asset_t *)asset;

  TTF_Font *font =
      (TTF_Font *)asset_cache_obj_get_or_create(ASSET_TEXT, filepath);
  text_asset->font = font;
  text_asset->text = text;
  text_asset->color = color;

  list_add(ASSET_LIST, asset);
}

void asset_reset_asset_list() {
  if (ASSET_LIST != NULL) {
    list_free(ASSET_LIST);
  }
  ASSET_LIST = list_init(INIT_CAPACITY, (free_func_t)asset_destroy);
}

list_t *asset_get_asset_list() { return ASSET_LIST; }

void asset_remove_body(body_t *body) {
  for (size_t i = 0; i < list_size(ASSET_LIST); i++) {
    asset_t *asset = (asset_t *)list_get(ASSET_LIST, i);
    if (asset->type == ASSET_IMAGE) {
      image_asset_t *im_asset = (image_asset_t *)asset;
      if (im_asset->body == body) {
        list_remove(ASSET_LIST, i);
        asset_destroy(asset);
      }
    }
  }
}

void asset_render(asset_t *asset) {
  switch (asset->type) {
  case (ASSET_IMAGE): {
    image_asset_t *im_asset = (image_asset_t *)asset;
    if (im_asset->body == NULL) {
      sdl_render_image(im_asset->texture, &(asset->bounding_box));
    } else {
      SDL_Rect rect = sdl_get_body_bounding_box(im_asset->body);
      sdl_render_image(im_asset->texture, &rect);
    }
    break;
  }
  case (ASSET_TEXT): {
    text_asset_t *text_asset = (text_asset_t *)asset;
    SDL_Color color = {.r = text_asset->color.red * 255,
                       .g = text_asset->color.green * 255,
                       .b = text_asset->color.blue * 255,
                       .a = 255};
    sdl_render_text(text_asset->font, text_asset->text, color,
                    &(text_asset->base.bounding_box));

    break;
  }
  }
}

void asset_destroy(asset_t *asset) { free(asset); }

void asset_replace(body_t *body, const char *filepath) {
  asset_remove_body(body);
  asset_make_image_with_body(filepath, body);
}

body_t *asset_get_body(asset_t *asset) {
  image_asset_t *im_asset = (image_asset_t *)asset;
  return im_asset->body;
}