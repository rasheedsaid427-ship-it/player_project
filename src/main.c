#include <stdio.h>
#include <stdlib.h>
#include "player.h"

int wrapChoice(int value, int max_value)
{
    if (value < 0)
        return max_value - 1;
    if (value >= max_value)
        return 0;

    return value;
}

void drawTextLine(SDL_Renderer *renderer, TTF_Font *font, char *text, int x, int y, SDL_Color color)
{
    SDL_Surface *surface;
    SDL_Texture *texture;
    SDL_Rect dst;

    if (!font)
        return;

    surface = TTF_RenderText_Solid(font, text, color);
    if (!surface)
        return;

    texture = SDL_CreateTextureFromSurface(renderer, surface);
    if (!texture) {
        SDL_FreeSurface(surface);
        return;
    }

    dst.x = x;
    dst.y = y;
    dst.w = surface->w;
    dst.h = surface->h;
    SDL_RenderCopy(renderer, texture, NULL, &dst);
    SDL_DestroyTexture(texture);
    SDL_FreeSurface(surface);
}

void drawMenu(SDL_Renderer *renderer, TTF_Font *font, int cursor, int waiting_item,
              int p1_character, int p1_outfit, int p2_character, int p2_outfit,
              Controls *controls1, Controls *controls2, PlayerData *data)
{
    SDL_Rect left_panel;
    SDL_Rect right_panel;
    SDL_Rect footer_panel;
    SDL_Rect start_button;
    SDL_Color title_color = {120, 220, 255, 255};
    SDL_Color normal_color = {220, 232, 255, 255};
    SDL_Color selected_color = {255, 220, 120, 255};
    SDL_Color waiting_color = {120, 255, 190, 255};
    SDL_Color fill_color = {18, 30, 60, 210};
    SDL_Color border_color = {70, 170, 255, 255};
    SDL_Color line_color;
    SDL_Surface *surface;
    SDL_Texture *texture;
    SDL_Rect dst;
    SDL_BlendMode old_mode;
    SDL_Rect viewport;
    SDL_Scancode code;
    char *name;
    char line[160];
    int i;
    int menu_ids[17];
    char *labels[17];
    char *values[17];

    menu_ids[0] = 0;
    menu_ids[1] = 1;
    menu_ids[2] = 2;
    menu_ids[3] = 3;
    menu_ids[4] = 4;
    menu_ids[5] = 5;
    menu_ids[6] = 6;
    menu_ids[7] = 7;
    menu_ids[8] = 8;
    menu_ids[9] = 9;
    menu_ids[10] = 10;
    menu_ids[11] = 11;
    menu_ids[12] = 12;
    menu_ids[13] = 13;
    menu_ids[14] = 14;
    menu_ids[15] = 15;
    menu_ids[16] = 16;

    labels[0] = "Character";
    labels[1] = "Outfit";
    labels[2] = "Move Left";
    labels[3] = "Move Right";
    labels[4] = "Crouch";
    labels[5] = "Run";
    labels[6] = "Jump";
    labels[7] = "Attack";
    labels[8] = "Character";
    labels[9] = "Outfit";
    labels[10] = "Move Left";
    labels[11] = "Move Right";
    labels[12] = "Crouch";
    labels[13] = "Run";
    labels[14] = "Jump";
    labels[15] = "Attack";
    labels[16] = "START GAME";

    values[0] = playerCharacterName(p1_character, data);
    values[1] = playerOutfitName(p1_outfit, data);
    values[8] = playerCharacterName(p2_character, data);
    values[9] = playerOutfitName(p2_outfit, data);

    code = controls1->left;
    name = (char *)SDL_GetScancodeName(code);
    if (!name || !name[0]) name = "None";
    values[2] = name;
    code = controls1->right;
    name = (char *)SDL_GetScancodeName(code);
    if (!name || !name[0]) name = "None";
    values[3] = name;
    code = controls1->down;
    name = (char *)SDL_GetScancodeName(code);
    if (!name || !name[0]) name = "None";
    values[4] = name;
    code = controls1->run;
    name = (char *)SDL_GetScancodeName(code);
    if (!name || !name[0]) name = "None";
    values[5] = name;
    code = controls1->jump;
    name = (char *)SDL_GetScancodeName(code);
    if (!name || !name[0]) name = "None";
    values[6] = name;
    code = controls1->attack;
    name = (char *)SDL_GetScancodeName(code);
    if (!name || !name[0]) name = "None";
    values[7] = name;
    code = controls2->left;
    name = (char *)SDL_GetScancodeName(code);
    if (!name || !name[0]) name = "None";
    values[10] = name;
    code = controls2->right;
    name = (char *)SDL_GetScancodeName(code);
    if (!name || !name[0]) name = "None";
    values[11] = name;
    code = controls2->down;
    name = (char *)SDL_GetScancodeName(code);
    if (!name || !name[0]) name = "None";
    values[12] = name;
    code = controls2->run;
    name = (char *)SDL_GetScancodeName(code);
    if (!name || !name[0]) name = "None";
    values[13] = name;
    code = controls2->jump;
    name = (char *)SDL_GetScancodeName(code);
    if (!name || !name[0]) name = "None";
    values[14] = name;
    code = controls2->attack;
    name = (char *)SDL_GetScancodeName(code);
    if (!name || !name[0]) name = "None";
    values[15] = name;
    values[16] = "";

    left_panel.x = 32;
    left_panel.y = 100;
    left_panel.w = 350;
    left_panel.h = 280;
    right_panel.x = 418;
    right_panel.y = 100;
    right_panel.w = 350;
    right_panel.h = 280;
    start_button.x = 260;
    start_button.y = 394;
    start_button.w = 280;
    start_button.h = 44;
    footer_panel.x = 32;
    footer_panel.y = 450;
    footer_panel.w = 736;
    footer_panel.h = 138;

    SDL_SetRenderDrawColor(renderer, 8, 18, 40, 255);
    SDL_RenderClear(renderer);

    SDL_GetRenderDrawBlendMode(renderer, &old_mode);
    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(renderer, fill_color.r, fill_color.g, fill_color.b, fill_color.a);
    SDL_RenderFillRect(renderer, &left_panel);
    SDL_RenderFillRect(renderer, &right_panel);
    SDL_RenderFillRect(renderer, &footer_panel);
    SDL_RenderFillRect(renderer, &start_button);
    SDL_SetRenderDrawColor(renderer, border_color.r, border_color.g, border_color.b, border_color.a);
    SDL_RenderDrawRect(renderer, &left_panel);
    SDL_RenderDrawRect(renderer, &right_panel);
    SDL_RenderDrawRect(renderer, &footer_panel);
    SDL_RenderDrawRect(renderer, &start_button);
    SDL_SetRenderDrawBlendMode(renderer, old_mode);

    drawTextLine(renderer, font, "PLAYER SETUP", 285, 26, title_color);
    drawTextLine(renderer, font, "Choose the character, outfit, and game controls for each player", 86, 58, normal_color);
    drawTextLine(renderer, font, "PLAYER 1", left_panel.x + 105, left_panel.y + 14, title_color);
    drawTextLine(renderer, font, "PLAYER 2", right_panel.x + 105, right_panel.y + 14, title_color);

    for (i = 0; i < 8; i++) {
        line_color = normal_color;
        if (cursor == menu_ids[i])
            line_color = selected_color;
        if (waiting_item == menu_ids[i])
            line_color = waiting_color;
        snprintf(line, sizeof(line), "%s: %s", labels[i], values[i]);
        drawTextLine(renderer, font, line, left_panel.x + 18, left_panel.y + 52 + i * 30, line_color);
    }

    for (i = 8; i < 16; i++) {
        line_color = normal_color;
        if (cursor == menu_ids[i])
            line_color = selected_color;
        if (waiting_item == menu_ids[i])
            line_color = waiting_color;
        snprintf(line, sizeof(line), "%s: %s", labels[i], values[i]);
        drawTextLine(renderer, font, line, right_panel.x + 18, right_panel.y + 52 + (i - 8) * 30, line_color);
    }

    if (cursor == 16)
        drawTextLine(renderer, font, labels[16], 336, 406, selected_color);
    else
        drawTextLine(renderer, font, labels[16], 336, 406, normal_color);

    drawTextLine(renderer, font, "Menu guide", footer_panel.x + 16, footer_panel.y + 14, title_color);
    drawTextLine(renderer, font, "Up / Down: move inside the menu", footer_panel.x + 16, footer_panel.y + 46, normal_color);
    drawTextLine(renderer, font, "Left / Right: change character or outfit", footer_panel.x + 16, footer_panel.y + 72, normal_color);
    drawTextLine(renderer, font, "Enter on a control: wait for a new key", footer_panel.x + 16, footer_panel.y + 98, normal_color);
    drawTextLine(renderer, font, "Enter on START GAME: begin   |   Esc: quit or cancel binding", footer_panel.x + 16, footer_panel.y + 124, normal_color);

    if (waiting_item >= 0)
        drawTextLine(renderer, font, "Press a key now...", 308, 432, waiting_color);

    SDL_RenderGetViewport(renderer, &viewport);
    dst.x = viewport.x;
    dst.y = viewport.y;
    dst.w = viewport.w;
    dst.h = viewport.h;
    surface = NULL;
    texture = NULL;
    SDL_RenderPresent(renderer);
}

void buildCamera(SDL_Rect *camera, int map_w, int map_h, int player_x, int viewport_w, int viewport_h, GameData *game)
{
    camera->w = game->level_view_w * viewport_w / game->screen_w;
    camera->h = game->level_view_h * viewport_h / game->screen_h;
    if (camera->w < 1) camera->w = 1;
    if (camera->h < 1) camera->h = 1;
    camera->x = player_x - camera->w / 2;
    if (camera->x < 0)
        camera->x = 0;
    if (camera->x + camera->w > map_w)
        camera->x = map_w - camera->w;
    camera->y = game->level_camera_y;
    if (camera->y < 0)
        camera->y = 0;
    if (camera->y + camera->h > map_h)
        camera->y = map_h - camera->h;
}

void drawHud(Player *p, SDL_Renderer *renderer, TTF_Font *font, char *label, int x, int y, GameData *game)
{
    SDL_Color white = {255, 255, 255, 255};
    SDL_Surface *surface;
    SDL_Texture *texture;
    SDL_Rect dst;
    char line[80];

    if (!font)
        return;

    snprintf(line, sizeof(line), "%s Score: %d", label, p->score);
    surface = TTF_RenderText_Solid(font, line, white);
    if (surface) {
        texture = SDL_CreateTextureFromSurface(renderer, surface);
        dst.x = x;
        dst.y = y;
        dst.w = surface->w;
        dst.h = surface->h;
        SDL_RenderCopy(renderer, texture, NULL, &dst);
        SDL_DestroyTexture(texture);
        SDL_FreeSurface(surface);
    }

    snprintf(line, sizeof(line), "%s Lives: %d", label, p->lives);
    surface = TTF_RenderText_Solid(font, line, white);
    if (surface) {
        texture = SDL_CreateTextureFromSurface(renderer, surface);
        dst.x = x;
        dst.y = y + game->font_size + 4;
        dst.w = surface->w;
        dst.h = surface->h;
        SDL_RenderCopy(renderer, texture, NULL, &dst);
        SDL_DestroyTexture(texture);
        SDL_FreeSurface(surface);
    }
}

int main(void)
{
    GameData game;
    PlayerData data;
    SDL_Window *window;
    SDL_Renderer *renderer;
    TTF_Font *font;
    SDL_Surface *bg_surface;
    SDL_Texture *bg_texture;
    SDL_Event event;
    SDL_Rect left_view;
    SDL_Rect right_view;
    SDL_Rect full_view;
    SDL_Rect left_camera;
    SDL_Rect right_camera;
    SDL_Rect body_box;
    SDL_Rect attack_box;
    SDL_Rect dest_rect;
    Uint8 *keys;
    Uint32 previous_time;
    Uint32 current_time;
    Uint32 dt;
    Player player1;
    Player player2;
    Controls controls1;
    Controls controls2;
    int bg_w;
    int bg_h;
    int running;
    int in_menu;
    int cursor;
    int waiting_item;
    int p1_character;
    int p1_outfit;
    int p2_character;
    int p2_outfit;
    int p1_jump_pressed;
    int p1_attack_pressed;
    int p2_jump_pressed;
    int p2_attack_pressed;
    int p1_left;
    int p1_right;
    int p1_down;
    int p1_run;
    int p2_left;
    int p2_right;
    int p2_down;
    int p2_run;

    loadPlayerData(&data, &game);

    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        fprintf(stderr, "SDL_Init: %s\n", SDL_GetError());
        return EXIT_FAILURE;
    }
    if (!(IMG_Init(IMG_INIT_PNG) & IMG_INIT_PNG)) {
        fprintf(stderr, "IMG_Init: %s\n", IMG_GetError());
        SDL_Quit();
        return EXIT_FAILURE;
    }
    if (TTF_Init() < 0) {
        fprintf(stderr, "TTF_Init: %s\n", TTF_GetError());
        IMG_Quit();
        SDL_Quit();
        return EXIT_FAILURE;
    }

    window = SDL_CreateWindow(game.window_title, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                              game.screen_w, game.screen_h, SDL_WINDOW_SHOWN);
    if (!window) {
        fprintf(stderr, "Window: %s\n", SDL_GetError());
        TTF_Quit();
        IMG_Quit();
        SDL_Quit();
        return EXIT_FAILURE;
    }

    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (!renderer) {
        fprintf(stderr, "Renderer: %s\n", SDL_GetError());
        SDL_DestroyWindow(window);
        TTF_Quit();
        IMG_Quit();
        SDL_Quit();
        return EXIT_FAILURE;
    }

    font = TTF_OpenFont(game.font_path, 18);
    if (!font)
        fprintf(stderr, "Font: %s\n", TTF_GetError());

    controls1.left = SDL_SCANCODE_LEFT;
    controls1.right = SDL_SCANCODE_RIGHT;
    controls1.down = SDL_SCANCODE_DOWN;
    controls1.run = SDL_SCANCODE_RSHIFT;
    controls1.jump = SDL_SCANCODE_SPACE;
    controls1.attack = SDL_SCANCODE_RCTRL;
    controls2.left = SDL_SCANCODE_A;
    controls2.right = SDL_SCANCODE_D;
    controls2.down = SDL_SCANCODE_S;
    controls2.run = SDL_SCANCODE_LSHIFT;
    controls2.jump = SDL_SCANCODE_W;
    controls2.attack = SDL_SCANCODE_LCTRL;

    p1_character = 0;
    p1_outfit = 0;
    p2_character = 1;
    p2_outfit = 1;
    cursor = 0;
    waiting_item = -1;
    in_menu = 1;
    while (in_menu) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                in_menu = 0;
                cursor = game.menu_start + 100;
            }
            if (event.type == SDL_KEYDOWN && !event.key.repeat) {
                if (waiting_item >= 0) {
                    if (event.key.keysym.scancode == SDL_SCANCODE_ESCAPE) {
                        waiting_item = -1;
                    } else {
                        if (waiting_item == 2) controls1.left = event.key.keysym.scancode;
                        if (waiting_item == 3) controls1.right = event.key.keysym.scancode;
                        if (waiting_item == 4) controls1.down = event.key.keysym.scancode;
                        if (waiting_item == 5) controls1.run = event.key.keysym.scancode;
                        if (waiting_item == 6) controls1.jump = event.key.keysym.scancode;
                        if (waiting_item == 7) controls1.attack = event.key.keysym.scancode;
                        if (waiting_item == 10) controls2.left = event.key.keysym.scancode;
                        if (waiting_item == 11) controls2.right = event.key.keysym.scancode;
                        if (waiting_item == 12) controls2.down = event.key.keysym.scancode;
                        if (waiting_item == 13) controls2.run = event.key.keysym.scancode;
                        if (waiting_item == 14) controls2.jump = event.key.keysym.scancode;
                        if (waiting_item == 15) controls2.attack = event.key.keysym.scancode;
                        waiting_item = -1;
                    }
                } else if (event.key.keysym.scancode == SDL_SCANCODE_ESCAPE) {
                    in_menu = 0;
                    cursor = game.menu_start + 100;
                } else if (event.key.keysym.scancode == SDL_SCANCODE_UP) {
                    cursor = wrapChoice(cursor - 1, game.menu_count);
                } else if (event.key.keysym.scancode == SDL_SCANCODE_DOWN) {
                    cursor = wrapChoice(cursor + 1, game.menu_count);
                } else if (event.key.keysym.scancode == SDL_SCANCODE_LEFT) {
                    if (cursor == 0) p1_character = wrapChoice(p1_character - 1, data.character_count);
                    if (cursor == 1) p1_outfit = wrapChoice(p1_outfit - 1, data.outfit_count);
                    if (cursor == 8) p2_character = wrapChoice(p2_character - 1, data.character_count);
                    if (cursor == 9) p2_outfit = wrapChoice(p2_outfit - 1, data.outfit_count);
                } else if (event.key.keysym.scancode == SDL_SCANCODE_RIGHT) {
                    if (cursor == 0) p1_character = wrapChoice(p1_character + 1, data.character_count);
                    if (cursor == 1) p1_outfit = wrapChoice(p1_outfit + 1, data.outfit_count);
                    if (cursor == 8) p2_character = wrapChoice(p2_character + 1, data.character_count);
                    if (cursor == 9) p2_outfit = wrapChoice(p2_outfit + 1, data.outfit_count);
                } else if (event.key.keysym.scancode == SDL_SCANCODE_RETURN || event.key.keysym.scancode == SDL_SCANCODE_KP_ENTER) {
                    if (cursor == game.menu_start) {
                        in_menu = 0;
                    } else if ((cursor >= 2 && cursor <= 7) || (cursor >= 10 && cursor <= 15)) {
                        waiting_item = cursor;
                    } else {
                        cursor = wrapChoice(cursor + 1, game.menu_count);
                    }
                }
            }
        }
        if (cursor == game.menu_start + 100)
            break;
        drawMenu(renderer, font, cursor, waiting_item, p1_character, p1_outfit, p2_character, p2_outfit,
                 &controls1, &controls2, &data);
    }

    if (cursor == game.menu_start + 100) {
        if (font) TTF_CloseFont(font);
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        TTF_Quit();
        IMG_Quit();
        SDL_Quit();
        return EXIT_SUCCESS;
    }

    bg_surface = IMG_Load(game.bg_path);
    if (!bg_surface) {
        fprintf(stderr, "IMG_Load background: %s\n", IMG_GetError());
        if (font) TTF_CloseFont(font);
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        TTF_Quit();
        IMG_Quit();
        SDL_Quit();
        return EXIT_FAILURE;
    }
    bg_w = bg_surface->w;
    bg_h = bg_surface->h;
    bg_texture = SDL_CreateTextureFromSurface(renderer, bg_surface);
    SDL_FreeSurface(bg_surface);
    if (!bg_texture) {
        fprintf(stderr, "CreateTexture background: %s\n", SDL_GetError());
        if (font) TTF_CloseFont(font);
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        TTF_Quit();
        IMG_Quit();
        SDL_Quit();
        return EXIT_FAILURE;
    }

    player1.sprite = NULL;
    player2.sprite = NULL;
    if (initPlayer(&player1, renderer, game.player_start_x, game.player_start_y, 1, p1_character, p1_outfit, &data, &game) < 0) {
        SDL_DestroyTexture(bg_texture);
        if (font) TTF_CloseFont(font);
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        TTF_Quit();
        IMG_Quit();
        SDL_Quit();
        return EXIT_FAILURE;
    }
    if (initPlayer(&player2, renderer, game.player2_start_x, game.player2_start_y, 0, p2_character, p2_outfit, &data, &game) < 0) {
        SDL_DestroyTexture(player1.sprite);
        SDL_DestroyTexture(bg_texture);
        if (font) TTF_CloseFont(font);
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        TTF_Quit();
        IMG_Quit();
        SDL_Quit();
        return EXIT_FAILURE;
    }

    left_view.x = 0;
    left_view.y = 0;
    left_view.w = game.screen_w / 2;
    left_view.h = game.screen_h;
    right_view.x = game.screen_w / 2;
    right_view.y = 0;
    right_view.w = game.screen_w - left_view.w;
    right_view.h = game.screen_h;
    full_view.x = 0;
    full_view.y = 0;
    full_view.w = game.screen_w;
    full_view.h = game.screen_h;

    keys = (Uint8 *)SDL_GetKeyboardState(NULL);
    previous_time = SDL_GetTicks();
    running = 1;
    while (running) {
        p1_jump_pressed = 0;
        p1_attack_pressed = 0;
        p2_jump_pressed = 0;
        p2_attack_pressed = 0;
        current_time = SDL_GetTicks();
        dt = current_time - previous_time;
        previous_time = current_time;
        if (dt > 50)
            dt = 50;

        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT)
                running = 0;
            if (event.type == SDL_KEYDOWN && !event.key.repeat) {
                if (event.key.keysym.scancode == SDL_SCANCODE_ESCAPE)
                    running = 0;
                if (event.key.keysym.scancode == controls1.jump)
                    p1_jump_pressed = 1;
                if (event.key.keysym.scancode == controls1.attack)
                    p1_attack_pressed = 1;
                if (event.key.keysym.scancode == controls2.jump)
                    p2_jump_pressed = 1;
                if (event.key.keysym.scancode == controls2.attack)
                    p2_attack_pressed = 1;
            }
        }

        p1_left = keys[controls1.left];
        p1_right = keys[controls1.right];
        p1_down = keys[controls1.down];
        p1_run = keys[controls1.run];
        p2_left = keys[controls2.left];
        p2_right = keys[controls2.right];
        p2_down = keys[controls2.down];
        p2_run = keys[controls2.run];

        updatePlayer(&player1, dt, p1_left, p1_right, p1_down, p1_run, p1_jump_pressed, p1_attack_pressed, &data, &game);
        updatePlayer(&player2, dt, p2_left, p2_right, p2_down, p2_run, p2_jump_pressed, p2_attack_pressed, &data, &game);

        if (player1.lives > 0 && player2.lives > 0 && player1.attacking && !player1.attack_has_hit) {
            attack_box.y = (int)player1.y + game.frame_h / 3;
            attack_box.w = game.attack_box_w;
            attack_box.h = game.attack_box_h;
            if (player1.facing_right)
                attack_box.x = (int)player1.x + game.frame_w - 10;
            else
                attack_box.x = (int)player1.x - game.attack_box_w + 10;
            body_box.x = (int)player2.x + game.frame_w / 4;
            body_box.y = (int)player2.y + 10;
            body_box.w = game.frame_w / 2;
            body_box.h = game.frame_h - 10;
            if (SDL_HasIntersection(&attack_box, &body_box)) {
                player1.score += 100;
                player1.attack_has_hit = 1;
                if (player2.lives > 1) {
                    player2.lives--;
                    player2.x = player2.spawn_x;
                    player2.y = player2.spawn_y;
                    player2.ground_y = (int)player2.spawn_y;
                    player2.vx = 0;
                    player2.vy = 0.0f;
                    player2.jumping = 0;
                    player2.attacking = 0;
                    player2.attack_has_hit = 0;
                    player2.attack_timer = 0;
                    player2.attack_cooldown = 0;
                    player2.state = data.state_stop;
                    player2.frame = 0;
                    player2.anim_timer = 0;
                }
            }
        }

        if (player1.lives > 0 && player2.lives > 0 && player2.attacking && !player2.attack_has_hit) {
            attack_box.y = (int)player2.y + game.frame_h / 3;
            attack_box.w = game.attack_box_w;
            attack_box.h = game.attack_box_h;
            if (player2.facing_right)
                attack_box.x = (int)player2.x + game.frame_w - 10;
            else
                attack_box.x = (int)player2.x - game.attack_box_w + 10;
            body_box.x = (int)player1.x + game.frame_w / 4;
            body_box.y = (int)player1.y + 10;
            body_box.w = game.frame_w / 2;
            body_box.h = game.frame_h - 10;
            if (SDL_HasIntersection(&attack_box, &body_box)) {
                player2.score += 100;
                player2.attack_has_hit = 1;
                if (player1.lives > 1) {
                    player1.lives--;
                    player1.x = player1.spawn_x;
                    player1.y = player1.spawn_y;
                    player1.ground_y = (int)player1.spawn_y;
                    player1.vx = 0;
                    player1.vy = 0.0f;
                    player1.jumping = 0;
                    player1.attacking = 0;
                    player1.attack_has_hit = 0;
                    player1.attack_timer = 0;
                    player1.attack_cooldown = 0;
                    player1.state = data.state_stop;
                    player1.frame = 0;
                    player1.anim_timer = 0;
                }
            }
        }

        buildCamera(&left_camera, bg_w, bg_h, (int)player1.x, left_view.w, left_view.h, &game);
        buildCamera(&right_camera, bg_w, bg_h, (int)player2.x, right_view.w, right_view.h, &game);

        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);

        SDL_RenderSetViewport(renderer, &left_view);
        dest_rect.x = 0;
        dest_rect.y = 0;
        dest_rect.w = left_view.w;
        dest_rect.h = left_view.h;
        SDL_RenderCopy(renderer, bg_texture, &left_camera, &dest_rect);
        drawPlayer(&player1, renderer, &left_camera, &game);
        drawPlayer(&player2, renderer, &left_camera, &game);
        drawHud(&player1, renderer, font, "P1", 10, 10, &game);

        SDL_RenderSetViewport(renderer, &right_view);
        dest_rect.x = 0;
        dest_rect.y = 0;
        dest_rect.w = right_view.w;
        dest_rect.h = right_view.h;
        SDL_RenderCopy(renderer, bg_texture, &right_camera, &dest_rect);
        drawPlayer(&player1, renderer, &right_camera, &game);
        drawPlayer(&player2, renderer, &right_camera, &game);
        drawHud(&player2, renderer, font, "P2", 10, 10, &game);

        SDL_RenderSetViewport(renderer, &full_view);
        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        SDL_RenderDrawLine(renderer, game.screen_w / 2, 0, game.screen_w / 2, game.screen_h);
        SDL_RenderPresent(renderer);
    }

    SDL_DestroyTexture(player2.sprite);
    SDL_DestroyTexture(player1.sprite);
    SDL_DestroyTexture(bg_texture);
    if (font) TTF_CloseFont(font);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    TTF_Quit();
    IMG_Quit();
    SDL_Quit();
    return EXIT_SUCCESS;
}
