#ifndef PLAYER_H
#define PLAYER_H


#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>

typedef struct {
    char *path;
    char *name;
    int frame_x[6];
    int frame_w[6];
    int row_y[7];
    int row_h[7];
    int sprite_faces_right;
} CharacterSheet;

typedef struct {
    char *name;
    Uint8 r;
    Uint8 g;
    Uint8 b;
} OutfitStyle;

typedef struct {
    int state_stop;
    int state_walk;
    int state_run;
    int state_jump;
    int state_crouch;
    int state_damage;
    int state_death;
    int character_count;
    int outfit_count;
    CharacterSheet characters[2];
    OutfitStyle outfits[4];
} PlayerData;

typedef struct {
    int screen_w;
    int screen_h;
    char *window_title;
    int walk_speed;
    int run_speed;
    float jump_force;
    float gravity;
    int frame_w;
    int frame_h;
    char *bg_path;
    char *font_path;
    int font_size;
    int player_start_x;
    int player_start_y;
    int player2_start_x;
    int player2_start_y;
    int initial_lives;
    int level_camera_y;
    int level_view_w;
    int level_view_h;
    int attack_duration_ms;
    int attack_cooldown_ms;
    int attack_box_w;
    int attack_box_h;
    int sprite_row_walk;
    int sprite_row_run;
    int sprite_row_stop;
    int sprite_row_jump;
    int sprite_row_damage;
    int sprite_row_attack;
    int sprite_row_death;
    int frames_run;
    int frames_stop;
    int frames_walk;
    int frames_jump;
    int frames_crouch;
    int frames_damage;
    int frames_attack;
    int frames_death;
    int menu_count;
    int menu_start;
} GameData;

typedef struct {
    SDL_Scancode left;
    SDL_Scancode right;
    SDL_Scancode down;
    SDL_Scancode run;
    SDL_Scancode jump;
    SDL_Scancode attack;
} Controls;

typedef struct {
    float x;
    float y;
    float spawn_x;
    float spawn_y;
    int ground_y;
    float vy;
    int jumping;
    int vx;
    int facing_right;
    int sprite_faces_right;
    int character_id;
    int outfit_id;
    Uint8 color_r;
    Uint8 color_g;
    Uint8 color_b;
    SDL_Texture *sprite;
    SDL_Rect posSprite;
    SDL_Rect posScreen;
    int state;
    int frame;
    Uint32 anim_timer;
    Uint32 anim_delay;
    int attacking;
    int attack_has_hit;
    Uint32 attack_timer;
    Uint32 attack_cooldown;
    int score;
    int lives;
} Player;

void loadPlayerData(PlayerData *data, GameData *game);
char *playerCharacterName(int character_id, PlayerData *data);
char *playerOutfitName(int outfit_id, PlayerData *data);
int initPlayer(Player *p, SDL_Renderer *renderer, int start_x, int start_y, int facing_right,
               int character_id, int outfit_id, PlayerData *data, GameData *game);
void updatePlayer(Player *p, Uint32 dt, int move_left, int move_right, int move_down, int running,
                  int jump_pressed, int attack_pressed, PlayerData *data, GameData *game);
void drawPlayer(Player *p, SDL_Renderer *renderer, SDL_Rect *cam, GameData *game);
#endif
