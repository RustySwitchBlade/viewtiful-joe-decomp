#include "game_entity.h"

extern void (*lbl_8021A57C[])(GameEntity*);

void fn_80079520(GameEntity* entity) {
    lbl_8021A57C[entity->state95](entity);
}
