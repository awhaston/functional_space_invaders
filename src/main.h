#ifndef MAIN_H
#define MAIN_H

#include "raylib.h"
#include <stdbool.h>

#ifdef DEBUG
    #define TODO(msg) printf("[TODO] %s:%d: %s\n", __FILE__, __LINE__, msg)
    #define LOG(msg, ...) printf("[DEBUG] " msg "\n", ##__VA_ARGS__)
#else
    #define LOG(msg, ...) {do {} while (0);}
    #define TODO(msg) {do {} while (0);}
#endif


enum EntityType {
    ENTITY_PLAYER,
    ENTITY_ENEMY,
    ENTITY_BULLET
};

struct Entity {
    enum EntityType type;
    Vector2 position;
    int height;
    int width;
    int health;
    float speed;
    Color color;
    bool is_active;
    union {
        struct {
            int fireRate; // in ticks
        } playerData;
        struct {
            int damage;
        } enemyData;
        struct {
            int damage;
            int lifetime; // in ticks
        } bulletData;
    };
};

struct Events {
    bool up;
    bool down;
    bool left;
    bool right;
    bool shoot;
    bool spawn_enemy;
    bool increase_level;
    bool quit;
};

#define MAX_ENEMIES 100
#define MAX_BULLETS 1000
#define PLAYER 0

struct Bullets {
    struct Entity bullets[MAX_BULLETS];
    int len;
};

struct Enemies {
    struct Entity enemies[MAX_ENEMIES];
    int len;
};

struct GameState {
    struct Entity player;
    struct Events events;
    struct Enemies enemy;
    struct Bullets bullet;
    int tick;
    int score;
    int level;
    bool is_game_over;
};
struct GameState init_game();
void render_ui(struct GameState *gameState);
struct Entity create_player(Vector2 position);
void render_game(struct GameState *gameState);
struct GameState update_collisions(struct GameState gameState);

struct GameState add_player(struct GameState gameState);
struct Entity create_player(Vector2 position);
struct Entity update_player(struct GameState *gameState);
void render_player(struct GameState *gameState);

void render_bullets(struct GameState *gameState);
struct Entity create_bullet(Vector2 position);
struct Bullets update_bullets(struct GameState *gameState);


void render_enemies(struct GameState *gameState);
struct Enemies update_enemies(struct GameState *gameState);

struct Events update_events(struct GameState *gameState);

struct GameState update_game(struct GameState gameState);
void cleanup_game(struct GameState *gameState);
int update_tick(int currentTick);
int update_enitity_y(int x, float speed);
int update_enitity_x(int x, float speed);


#endif // MAIN_H
