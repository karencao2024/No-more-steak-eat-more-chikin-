// #include "object.h"

// const double RESET_BACK = 200;

// // typedef enum object_type {
// //     SPIKES = 0,
// //     STATIONARY_FARMER = 1,
// //     SHOOTING_FARMER = 2,
// //     GRASS = 3,
// //     BULLET = 4,
// // } object_type_t;

// object_t objects[] = {
//     {
//         .info = "spikes",
//         .color = (color_t){1, 0, 0},
//         .mass = 10,
//         .width = 100,
//         .height = 50,
//         .file_path = "assets/stake_object_sprite.png",
//         .handler = nothing_handler,
//         .velocity = {0, 0},
//     },
//     {
//         .info = "stationary farmer",
//         .color = (color_t){1, 0, 0},
//         .mass = 10,
//         .width = 50,
//         .height = 100,
//         .file_path = "assets/farmer_stake_sprite_flipped.png",
//         .handler = nothing_handler,
//         .velocity = {0, 0},
//     },
//     {
//         .info = "shooting farmer",
//         .color = (color_t){1, 0, 0},
//         .mass = 10,
//         .width = 50,
//         .height = 100,
//         .file_path = "assets/farmer_shooting_sprite_flipped.png",
//         .handler = nothing_handler,
//         .velocity = {0, 0},
//     },
//     {
//         .info = "grass",
//         .color = (color_t){1, 0, 0},
//         .mass = 10,
//         .width = 50,
//         .height = 50,
//         .file_path = "assets/health_grass_sprite.png",
//         .handler = nothing_handler, // shoudl actually be health boost
//         .velocity = {0, 0},
//     },
//     {.info = "bullet",
//      .color = (color_t){1, 0, 0},
//      .mass = 10,
//      .width = 10,
//      .height = 10,
//      .file_path = "assets/bullet_sprite_flipped.png",
//      .handler = nothing_handler,
//      .velocity = {-80, 0}}

// };

// object_t *object_make(scene_t *scene, body_t *player, vector_t object_base,
// size_t index) {
//     object_t object = objects[index];
//     vector_t object_center = {.x = object_base.x, .y = object_base.y +
//     object.height};
//   body_t *body =
//       shape_make_rectangle(object.width, object.height, object.mass,
//                            object.color, object_center, (void *)object.info);
//   body_set_velocity(body, object.velocity);
//   scene_add_body(scene, body);
//   create_collision(scene, player, body, object.handler, NULL, 0,
//                    NULL);
//   asset_make_image_with_body(object.file_path, body);
// }
