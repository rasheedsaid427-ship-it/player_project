#include <stdio.h>
#include "player.h"

void loadPlayerData(PlayerData *data, GameData *game)
{
    data->state_stop = 0;
    data->state_walk = 1;
    data->state_run = 2;
    data->state_jump = 3;
    data->state_crouch = 4;
    data->state_damage = 5;
    data->state_death = 6;
    data->character_count = 2;
    data->outfit_count = 4;

    data->characters[0].path = "assets/hd_restoration_result_image.png";
    data->characters[0].name = "Astronaut";
    data->characters[0].frame_x[0] = 0;
    data->characters[0].frame_x[1] = 158;
    data->characters[0].frame_x[2] = 316;
    data->characters[0].frame_x[3] = 473;
    data->characters[0].frame_x[4] = 631;
    data->characters[0].frame_x[5] = 789;
    data->characters[0].frame_w[0] = 156;
    data->characters[0].frame_w[1] = 156;
    data->characters[0].frame_w[2] = 156;
    data->characters[0].frame_w[3] = 156;
    data->characters[0].frame_w[4] = 156;
    data->characters[0].frame_w[5] = 155;
    data->characters[0].row_y[0] = 0;
    data->characters[0].row_y[1] = 160;
    data->characters[0].row_y[2] = 320;
    data->characters[0].row_y[3] = 480;
    data->characters[0].row_y[4] = 640;
    data->characters[0].row_y[5] = 800;
    data->characters[0].row_y[6] = 960;
    data->characters[0].row_h[0] = 160;
    data->characters[0].row_h[1] = 160;
    data->characters[0].row_h[2] = 160;
    data->characters[0].row_h[3] = 160;
    data->characters[0].row_h[4] = 160;
    data->characters[0].row_h[5] = 160;
    data->characters[0].row_h[6] = 160;
    data->characters[0].sprite_faces_right = 1;

    data->characters[1].path = "assets/cyborg_sprite.png";
    data->characters[1].name = "Cyborg";
    data->characters[1].frame_x[0] = 0;
    data->characters[1].frame_x[1] = 84;
    data->characters[1].frame_x[2] = 168;
    data->characters[1].frame_x[3] = 252;
    data->characters[1].frame_x[4] = 336;
    data->characters[1].frame_x[5] = 420;
    data->characters[1].frame_w[0] = 84;
    data->characters[1].frame_w[1] = 84;
    data->characters[1].frame_w[2] = 84;
    data->characters[1].frame_w[3] = 84;
    data->characters[1].frame_w[4] = 84;
    data->characters[1].frame_w[5] = 85;
    data->characters[1].row_y[0] = 0;
    data->characters[1].row_y[1] = 86;
    data->characters[1].row_y[2] = 172;
    data->characters[1].row_y[3] = 258;
    data->characters[1].row_y[4] = 344;
    data->characters[1].row_y[5] = 430;
    data->characters[1].row_y[6] = 516;
    data->characters[1].row_h[0] = 86;
    data->characters[1].row_h[1] = 86;
    data->characters[1].row_h[2] = 86;
    data->characters[1].row_h[3] = 86;
    data->characters[1].row_h[4] = 86;
    data->characters[1].row_h[5] = 86;
    data->characters[1].row_h[6] = 84;
    data->characters[1].sprite_faces_right = 1;

    data->outfits[0].name = "Standard";
    data->outfits[0].r = 255;
    data->outfits[0].g = 255;
    data->outfits[0].b = 255;
    data->outfits[1].name = "Gold";
    data->outfits[1].r = 255;
    data->outfits[1].g = 225;
    data->outfits[1].b = 160;
    data->outfits[2].name = "Green";
    data->outfits[2].r = 190;
    data->outfits[2].g = 255;
    data->outfits[2].b = 190;
    data->outfits[3].name = "Pink";
    data->outfits[3].r = 255;
    data->outfits[3].g = 190;
    data->outfits[3].b = 255;

    game->screen_w = 1000;
    game->screen_h = 800;
    game->window_title = "SDL2 Game";
    game->walk_speed = 6;
    game->run_speed = 9;
    game->jump_force = -20.0f;
    game->gravity = 0.6f;
    game->frame_w = 234;
    game->frame_h = 240;
    game->bg_path = "assets/side_scroll_bg.png";
    game->font_path = "assets/font.ttf";
    game->font_size = 24;
    game->player_start_x = 100;
    game->player_start_y = 1300;
    game->player2_start_x = 300;
    game->player2_start_y = 1300;
    game->initial_lives = 3;
    game->level_camera_y = 800;
    game->level_view_w = 1600;
    game->level_view_h = 1500;
    game->attack_duration_ms = 180;
    game->attack_cooldown_ms = 320;
    game->attack_box_w = 55;
    game->attack_box_h = 40;
    game->sprite_row_walk = 0;
    game->sprite_row_run = 1;
    game->sprite_row_stop = 2;
    game->sprite_row_jump = 3;
    game->sprite_row_damage = 4;
    game->sprite_row_attack = 5;
    game->sprite_row_death = 6;
    game->frames_run = 6;
    game->frames_stop = 4;
    game->frames_walk = 6;
    game->frames_jump = 6;
    game->frames_crouch = 2;
    game->frames_damage = 6;
    game->frames_attack = 5;
    game->frames_death = 6;
    game->menu_count = 17;
    game->menu_start = 16;
}

char *playerCharacterName(int character_id, PlayerData *data)
{
    if (character_id < 0 || character_id >= data->character_count)
        character_id = 0;

    return data->characters[character_id].name;
}

char *playerOutfitName(int outfit_id, PlayerData *data)
{
    if (outfit_id < 0 || outfit_id >= data->outfit_count)
        outfit_id = 0;

    return data->outfits[outfit_id].name;
}

int initPlayer(Player *p, SDL_Renderer *renderer, int start_x, int start_y, int facing_right,
               int character_id, int outfit_id, PlayerData *data, GameData *game)
{
    SDL_Surface *surf;

    if (character_id < 0 || character_id >= data->character_count)
        character_id = 0;
    if (outfit_id < 0 || outfit_id >= data->outfit_count)
        outfit_id = 0;

    surf = IMG_Load(data->characters[character_id].path);
    if (!surf) {
        fprintf(stderr, "IMG_Load sprite: %s\n", IMG_GetError());
        return -1;
    }

    p->sprite = SDL_CreateTextureFromSurface(renderer, surf);
    SDL_FreeSurface(surf);
    if (!p->sprite) {
        fprintf(stderr, "CreateTexture sprite: %s\n", SDL_GetError());
        return -1;
    }

    p->x = (float)start_x;
    p->y = (float)start_y;
    p->spawn_x = (float)start_x;
    p->spawn_y = (float)start_y;
    p->ground_y = start_y;
    p->vy = 0.0f;
    p->jumping = 0;
    p->vx = 0;
    p->facing_right = facing_right;
    p->sprite_faces_right = data->characters[character_id].sprite_faces_right;
    p->character_id = character_id;
    p->outfit_id = outfit_id;
    p->color_r = data->outfits[outfit_id].r;
    p->color_g = data->outfits[outfit_id].g;
    p->color_b = data->outfits[outfit_id].b;
    p->state = data->state_stop;
    p->frame = 0;
    p->anim_timer = 0;
    p->anim_delay = 160;
    p->attacking = 0;
    p->attack_has_hit = 0;
    p->attack_timer = 0;
    p->attack_cooldown = 0;
    p->score = 0;
    p->lives = game->initial_lives;
    p->posScreen.x = start_x;
    p->posScreen.y = start_y;
    p->posScreen.w = game->frame_w;
    p->posScreen.h = game->frame_h;
    p->posSprite.x = data->characters[character_id].frame_x[2];
    p->posSprite.y = data->characters[character_id].row_y[game->sprite_row_stop];
    p->posSprite.w = data->characters[character_id].frame_w[2];
    p->posSprite.h = data->characters[character_id].row_h[game->sprite_row_stop];

    return 0;
}

void updatePlayer(Player *p, Uint32 dt, int move_left, int move_right, int move_down, int running,
                  int jump_pressed, int attack_pressed, PlayerData *data, GameData *game)
{
    int row;
    int frame_count;
    int start_frame;
    int column;
    int speed;

    if (jump_pressed && !p->jumping && p->lives > 0) {
        p->jumping = 1;
        p->vy = game->jump_force;
    }

    if (attack_pressed && !p->attacking && p->attack_cooldown == 0 && p->lives > 0) {
        p->attacking = 1;
        p->attack_has_hit = 0;
        p->attack_timer = game->attack_duration_ms;
        p->attack_cooldown = game->attack_cooldown_ms;
        p->frame = 0;
        p->anim_timer = 0;
    }

    if (p->attack_timer > 0) {
        if (dt >= p->attack_timer) {
            p->attack_timer = 0;
            p->attacking = 0;
            p->attack_has_hit = 0;
            p->frame = 0;
        } else {
            p->attack_timer -= dt;
        }
    }

    if (p->attack_cooldown > 0) {
        if (dt >= p->attack_cooldown)
            p->attack_cooldown = 0;
        else
            p->attack_cooldown -= dt;
    }

    speed = running ? game->run_speed : game->walk_speed;
    if (p->lives <= 0) {
        p->vx = 0;
    } else if (p->attacking && !p->jumping) {
        p->vx = 0;
    } else if (move_right && !move_left) {
        p->vx = speed;
        p->facing_right = 1;
    } else if (move_left && !move_right) {
        p->vx = -speed;
        p->facing_right = 0;
    } else {
        p->vx = 0;
    }

    p->x += (float)p->vx;
    if (p->x < 0.0f)
        p->x = 0.0f;

    if (p->jumping) {
        p->vy += game->gravity;
        p->y += p->vy;
        if (p->y >= (float)p->ground_y) {
            p->y = (float)p->ground_y;
            p->vy = 0.0f;
            p->jumping = 0;
        }
    }

    if (p->lives <= 0) {
        p->state = data->state_death;
        row = game->sprite_row_death;
        frame_count = game->frames_death;
        p->anim_delay = 140;
    } else if (p->attacking) {
        row = game->sprite_row_attack;
        frame_count = game->frames_attack;
        p->anim_delay = 80;
    } else if (p->jumping) {
        p->state = data->state_jump;
        row = game->sprite_row_jump;
        frame_count = game->frames_jump;
        p->anim_delay = 95;
    } else if (move_down) {
        p->state = data->state_crouch;
        p->vx = 0;
        row = game->sprite_row_jump;
        frame_count = game->frames_crouch;
        p->anim_delay = 130;
    } else if (p->vx == 0) {
        p->state = data->state_stop;
        row = game->sprite_row_stop;
        frame_count = game->frames_stop;
        p->anim_delay = 160;
    } else if (running) {
        p->state = data->state_run;
        row = game->sprite_row_run;
        frame_count = game->frames_run;
        p->anim_delay = 70;
    } else {
        p->state = data->state_walk;
        row = game->sprite_row_walk;
        frame_count = game->frames_walk;
        p->anim_delay = 110;
    }

    p->anim_timer += dt;
    if (p->anim_timer >= p->anim_delay) {
        p->anim_timer = 0;
        if (p->lives <= 0) {
            if (p->frame < frame_count - 1)
                p->frame++;
        } else {
            p->frame++;
            if (p->frame >= frame_count)
                p->frame = 0;
        }
    }

    start_frame = 0;
    if (p->state == data->state_stop && p->lives > 0 && !p->attacking)
        start_frame = 2;

    column = start_frame + p->frame;
    if (column < 0)
        column = 0;
    if (column > 5)
        column = 5;

    p->posSprite.x = data->characters[p->character_id].frame_x[column];
    p->posSprite.y = data->characters[p->character_id].row_y[row];
    p->posSprite.w = data->characters[p->character_id].frame_w[column];
    p->posSprite.h = data->characters[p->character_id].row_h[row];
}

void drawPlayer(Player *p, SDL_Renderer *renderer, SDL_Rect *cam, GameData *game)
{
    SDL_RendererFlip flip;
    SDL_Rect viewport;
    SDL_Rect attack;
    float scale_x;
    float scale_y;
    int should_flip;

    SDL_RenderGetViewport(renderer, &viewport);
    scale_x = (float)viewport.w / (float)cam->w;
    scale_y = (float)viewport.h / (float)cam->h;

    p->posScreen.x = (int)(((float)p->x - (float)cam->x) * scale_x);
    p->posScreen.y = (int)(((float)p->y - (float)cam->y) * scale_y);
    p->posScreen.w = (int)((float)game->frame_w * scale_x);
    p->posScreen.h = (int)((float)game->frame_h * scale_y);
    if (p->posScreen.w < 1) p->posScreen.w = 1;
    if (p->posScreen.h < 1) p->posScreen.h = 1;

    should_flip = p->facing_right != p->sprite_faces_right;
    if (should_flip)
        flip = SDL_FLIP_HORIZONTAL;
    else
        flip = SDL_FLIP_NONE;

    SDL_SetTextureColorMod(p->sprite, p->color_r, p->color_g, p->color_b);
    SDL_RenderCopyEx(renderer, p->sprite, &p->posSprite, &p->posScreen, 0.0, NULL, flip);

    if (p->attacking) {
        attack.y = (int)(((p->y + (float)(game->frame_h / 3)) - (float)cam->y) * scale_y);
        attack.w = (int)((float)game->attack_box_w * scale_x);
        attack.h = (int)((float)game->attack_box_h * scale_y);
        if (p->facing_right)
            attack.x = (int)(((p->x + (float)(game->frame_w - 10)) - (float)cam->x) * scale_x);
        else
            attack.x = (int)(((p->x - (float)(game->attack_box_w - 10)) - (float)cam->x) * scale_x);
        if (attack.w < 1) attack.w = 1;
        if (attack.h < 1) attack.h = 1;
        SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
        SDL_SetRenderDrawColor(renderer, 255, 70, 70, 110);
        SDL_RenderFillRect(renderer, &attack);
        SDL_SetRenderDrawColor(renderer, 255, 220, 220, 220);
        SDL_RenderDrawRect(renderer, &attack);
        SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_NONE);
    }
}
