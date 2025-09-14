#include <stdlib.h>
#include <stdio.h>
#include <raylib.h>
#include <string.h>
#include "main.h"

int increment(int x) {
    return x + 1;
}

int decrement(int x) {
    return x - 1;
}

struct GameState init_game() {
    struct GameState game_state;
    memset(&game_state, 0, sizeof(struct GameState));
    game_state.enemy.len = 0;
    game_state.bullet.len = 0;
    game_state.tick = 0;
    game_state.score = 0;
    game_state.level = 1;
    game_state.is_game_over = false;
    return game_state;
}

struct GameState add_player(struct GameState game_state) {
    struct GameState n_game_state = game_state;
    n_game_state.player = create_player((Vector2){400, 300});
    return n_game_state;
}

void render_ui(struct GameState *game_state) {
    // Put this on the button left corner
    DrawText(TextFormat("Score: %d", game_state->score), 10, GetScreenHeight() - 20, 20, DARKGRAY);
    DrawText(TextFormat("Level: %d", game_state->level), 10, GetScreenHeight() - 40, 20, DARKGRAY);
    DrawText(TextFormat("Health: %d", game_state->player.health), 10, GetScreenHeight() - 60, 20, DARKGRAY);
    // if debug mode, show tick count
#if defined(DEBUG)
    DrawText(TextFormat("Tick: %d", game_state->tick), 10, GetScreenHeight() - 80, 20, DARKGRAY);
#endif
    if (game_state->is_game_over) {
        DrawText("Game Over!", GetScreenWidth() / 2 - MeasureText("Game Over!", 40) / 2, GetScreenHeight() / 2 - 20, 40, RED);
        DrawText(TextFormat("Final Score: %d", game_state->score), GetScreenWidth() / 2 - MeasureText(TextFormat("Final Score: %d", game_state->score), 20) / 2, GetScreenHeight() / 2 + 20, 20, DARKGRAY);
        DrawText("Press Q to Quit", GetScreenWidth() / 2 - MeasureText("Press Q to Quit", 20) / 2, GetScreenHeight() / 2 + 50, 20, DARKGRAY);
    }
}

void render_game(struct GameState *game_state) {
    BeginDrawing();
    ClearBackground(RAYWHITE);
    render_player(game_state);
    render_bullets(game_state);
    render_enemies(game_state);
    render_ui(game_state);
    EndDrawing();
}

int update_tick(int currentTick) {
    return currentTick + 1;
}

void render_enemies(struct GameState *game_state) {
    for (int i = 0; i < game_state->enemy.len ; i++) {
        struct Entity *enemy = &game_state->enemy.enemies[i];
        if (!enemy->is_active)
            continue;
        DrawRectangle(enemy->position.x, enemy->position.y, enemy->width, enemy->height, enemy->color);
    }
}

struct Entity create_enemy(Vector2 position, float speed) {
    struct Entity enemy;
    enemy.type = ENTITY_ENEMY;
    enemy.position = position;
    enemy.height = 50;
    enemy.width = 30;
    enemy.health = 50;
    enemy.speed = speed + rand() % 3; // Random speed variation
    enemy.color = GREEN;
    enemy.is_active = true;
    return enemy;
}

struct Enemies update_enemies(struct GameState *game_state) {
    struct Enemies enemies = game_state->enemy; 

    if (game_state->events.spawn_enemy && enemies.len < MAX_ENEMIES) {
        for (int i = 0; i < game_state->level + (rand() % 5); i++) {
            enemies.enemies[enemies.len] = create_enemy((Vector2){GetScreenWidth(), GetRandomValue(0, GetScreenHeight() - 50)}, 2.0f + game_state->level * 0.5f);
            enemies.len = increment(enemies.len);
        }
    }

    for (int i = 0; i < enemies.len; i++) {
        struct Entity enemy = enemies.enemies[i];
        enemy.position.x = update_enitity_x(enemy.position.x, -enemy.speed);
        if (enemy.position.x < -enemy.width) {
            // Remove enemy by shifting the array
            enemy.is_active = false;
        } else {
            enemies.enemies[i] = enemy; // Update enemy in array
        }
    }

    return enemies;
}

struct Events update_events(struct GameState *game_state) {
    struct Events events;
    if (game_state->tick % (250 / game_state->level) == 0) {
        events.spawn_enemy = true;
    }
    
    if (game_state->score >= game_state->level * 100) {
        events.increase_level = true;
    }

    events.up = IsKeyDown(KEY_UP);
    events.down = IsKeyDown(KEY_DOWN);
    events.left = IsKeyDown(KEY_LEFT);
    events.right = IsKeyDown(KEY_RIGHT);
    events.shoot = IsKeyDown(KEY_SPACE);
    events.quit = IsKeyPressed(KEY_Q);
    return events;
}

struct GameState update_collisions(struct GameState game_state) {
    struct GameState n_game_state = game_state;

    for (int bi = 0; bi < n_game_state.bullet.len; bi++) {
        struct Entity *bullet = &n_game_state.bullet.bullets[bi];
        if (!bullet->is_active)
            continue;

        for (int ei = 0; ei < n_game_state.enemy.len; ei++) {
            struct Entity *enemy = &n_game_state.enemy.enemies[ei];
            if (!enemy->is_active)
                continue;

            Rectangle bullet_rect = {bullet->position.x, bullet->position.y, bullet->width, bullet->height};
            Rectangle enemy_rect = {enemy->position.x, enemy->position.y, enemy->width, enemy->height};

            if (CheckCollisionRecs(bullet_rect, enemy_rect)) {
                // Bullet hits enemy
                enemy->health -= bullet->bulletData.damage;
                // Remove bullet by shifting the array
                bullet->is_active = false;

                if (enemy->health <= 0) {
                    // Enemy is destroyed
                    n_game_state.score += 10;
                    enemy->is_active = false; // Remove enemy
                }
                break; // Exit the inner loop since the bullet is gone
            }
        
        }
    }

    for (int ei = 0; ei < n_game_state.enemy.len; ei++) {
        struct Entity *enemy = &n_game_state.enemy.enemies[ei];

        if (!enemy->is_active)
            continue;

        Rectangle enemy_rect = {enemy->position.x, enemy->position.y, enemy->width, enemy->height};
        Rectangle player_rect = {n_game_state.player.position.x, n_game_state.player.position.y, n_game_state.player.width, n_game_state.player.height};

        if (CheckCollisionRecs(enemy_rect, player_rect)) {
            // Enemy hits player
            n_game_state.player.health -= 10;
            enemy->is_active = false; // Remove enemy
            if (n_game_state.player.health <= 0) {
                n_game_state.is_game_over = true;
            }
        }
    }


    return n_game_state;
}

struct Bullets compact_bullets(struct Bullets bullets) {
    struct Bullets compacted;
    compacted.len = 0;
    for (int i = 0; i < bullets.len; i++) {
        if (bullets.bullets[i].is_active) {
            compacted.bullets[compacted.len] = bullets.bullets[i];
            compacted.len = increment(compacted.len);
        }
    }
    return compacted;
}

struct Enemies compact_enemies(struct Enemies enemies) {
    struct Enemies compacted;
    compacted.len = 0;
    for (int i = 0; i < enemies.len; i++) {
        if (enemies.enemies[i].is_active) {
            compacted.enemies[compacted.len] = enemies.enemies[i];
            compacted.len = increment(compacted.len);
        }
    }
    return compacted;
}

struct GameState update_game(struct GameState game_state) {
    struct GameState n_game_state = game_state;
    n_game_state.tick = update_tick(n_game_state.tick);
    n_game_state.events = update_events(&n_game_state);
    n_game_state.player = update_player(&n_game_state);

    n_game_state.bullet = update_bullets(&n_game_state);
    n_game_state.enemy = update_enemies(&n_game_state);

    n_game_state = update_collisions(n_game_state);

    if (n_game_state.tick % 25 == 0) {
        n_game_state.bullet = compact_bullets(n_game_state.bullet);
        n_game_state.enemy = compact_enemies(n_game_state.enemy);
    }

    if (n_game_state.events.increase_level) {
        n_game_state.level = increment(n_game_state.level);
    }

    if (n_game_state.events.quit) {
        n_game_state.is_game_over = true;
    }

    return n_game_state;
}

int update_enitity_y(int x, float speed) {
    return x + speed;
}

int update_enitity_x(int x, float speed) {
    return x + speed;
}

struct Entity create_player(Vector2 position) {
    struct Entity player;
    player.type = ENTITY_PLAYER;
    player.position = position;
    player.height = 50;
    player.width = 30;
    player.health = 100;
    player.speed = 5.0f;
    player.color = BLUE;
    player.playerData.fireRate = 4;
    player.is_active = true;
    return player;
}

void render_player(struct GameState *game_state) {
    struct Entity *player = &game_state->player;

    DrawRectangle(player->position.x, player->position.y, player->width, player->height, player->color);
}

int update_player_x(int x, float speed, int width) {
    if (x - 1 < 0) {
        return x + 1; // Prevent moving out of bounds
    }
    if (x + 1 > GetScreenWidth() - width) {
        return x - 1; // Prevent moving out of bounds
    }

    return x + speed;
}

int update_player_y(int y, float speed, int height) {
    if (y - 1 < 0) {
        return y + 1; // Prevent moving out of bounds
    }
    if (y + 1 > GetScreenHeight() - height) {
        return y - 1; // Prevent moving out of bounds
    }

    return y + speed;
}

struct Entity update_player(struct GameState *game_state) {
    struct Entity player = game_state->player;
    if (game_state->events.up)
        player.position.y = update_player_y(player.position.y, -player.speed, player.height);
    if (game_state->events.down) 
        player.position.y = update_player_y(player.position.y, player.speed, player.height);
    if (game_state->events.left) 
        player.position.x = update_player_x(player.position.x, -player.speed, player.width);
    if (game_state->events.right) 
        player.position.x = update_player_x(player.position.x, player.speed, player.width);
    return player;
}

struct Entity create_bullet(Vector2 position) {
    struct Entity bullet;
    bullet.type = ENTITY_BULLET;
    bullet.position = position;
    bullet.height = 5;
    bullet.width = 10;
    bullet.health = 1;
    bullet.speed = 10.0f;
    bullet.color = RED;
    bullet.bulletData.damage = 10;
    bullet.bulletData.lifetime = 60; // lasts for 60 ticks
    bullet.is_active = true;
    return bullet;
}

void render_bullets(struct GameState *game_state) {
    for (int i = 0; i < game_state->bullet.len ; i++) {
        struct Entity *bullet = &game_state->bullet.bullets[i];
        if (!bullet->is_active)
            continue;
        DrawRectangle(bullet->position.x, bullet->position.y, bullet->width, bullet->height, bullet->color);
    }
}

struct Entity update_bullet(struct Entity bullet) {
    return bullet;
}

struct Bullets update_bullets(struct GameState *game_state) {
    struct Bullets bullets = game_state->bullet; 
    if (game_state->events.shoot && bullets.len < MAX_BULLETS && game_state->tick % game_state->player.playerData.fireRate == 0) {
        Vector2 bullet_position = {game_state->player.position.x + game_state->player.width, game_state->player.position.y + game_state->player.height / 2};
        bullets.bullets[bullets.len] = create_bullet(bullet_position);
        bullets.len = increment(bullets.len);
    }

    for (int i = 0; i < bullets.len; i++) {
        struct Entity bullet = bullets.bullets[i];
        bullet.position.x = update_enitity_x(bullet.position.x, bullet.speed);
        bullet.bulletData.lifetime = decrement(bullet.bulletData.lifetime);
        if (bullet.bulletData.lifetime <= 0 || bullet.position.x > GetScreenWidth() - bullet.width) {
            bullet.is_active = false;
        }
        bullets.bullets[i] = bullet; // Update bullet in array
    }

    return bullets;
}

void init_raylib() {
    LOG("Initializing window...");
    InitWindow(800, 600, "Game");
    SetTargetFPS(60);
    LOG("Window initialized.");
}

int main(void) {
    LOG("Starting game...");
    init_raylib();
    LOG("Creating player...");
    struct GameState game_state = init_game();
    LOG("Game initialized.");
    game_state = add_player(game_state);
    LOG("Player created.");

    LOG("Entering main game loop...");
    while (!WindowShouldClose()) {
        if (game_state.is_game_over) {
            render_game(&game_state);
            if (IsKeyPressed(KEY_Q)) {
                break;
            }
            continue;
        }
        game_state = update_game(game_state);
        render_game(&game_state);
    }

    CloseWindow();
    return 0;
}
