#include "forces.h"
#include "asset.h"  


void body_destructive_collision_handler(body_t *body1, body_t *body2, vector_t axis,
                                    void *aux, double force_const) {
                                       asset_remove_body(body1);
                                        body_remove(body1); 
                                        
                                        
                                    }
                                    

void create_body_destructive_collision(scene_t *scene, body_t *body1, body_t *body2) {
    create_collision(scene, body1, body2, body_destructive_collision_handler, NULL, 0, NULL);
}

