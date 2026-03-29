#define RAYGUI_IMPLEMENTATION

// TODO remove
#include <pcg.h>
#include <fcntl.h>
#include <stdlib.h>
#include <unistd.h>

#include <math.h>
#include "raylib.h"
#include "raygui.h"
#include "config.hpp"
#include "assets.hpp"
#include "client.hpp"
#include "game.hpp"

Settings settings;
extern Assets assets;

// TODO remove
uint64_t get_seed()
{
    uint64_t res;
    int fd = open("/dev/urandom", O_RDONLY);
    read(fd, &res, 8);
    close(fd);
    return res;
}

const char* ranks[] =
{
    "iron",
    "bronze",
    "silver",
    "gold",
    "platinum",
    "diamond",
    "master",
    "grandmaster",
    "legend",
};

static int min(double x, int y)
{
    if (x < y)
        return x;
    return y;
}

const char* get_rank(double rating)
{
    return ranks[min(floor(rating / RATING_RANGE), 8)];
}

void draw_piece(char piece, Vector2 pos, bool friendly)
{
    float scale = settings.height / 2200.0;

    switch (piece) {
        case p_king:
            if (friendly)
                DrawTextureEx(assets.king_white, pos, 0.0, scale, WHITE);
            else
                DrawTextureEx(assets.king_black, pos, 0.0, scale, WHITE);
            break;

        case p_queen:
            if (friendly)
                DrawTextureEx(assets.queen_white, pos, 0.0, scale, WHITE);
            else
                DrawTextureEx(assets.queen_black, pos, 0.0, scale, WHITE);
            break;

        case p_rook:
            if (friendly)
                DrawTextureEx(assets.rook_white, pos, 0.0, scale, WHITE);
            else
                DrawTextureEx(assets.rook_black, pos, 0.0, scale, WHITE);
            break;

        case p_bishop:
            if (friendly)
                DrawTextureEx(assets.bishop_white, pos, 0.0, scale, WHITE);
            else
                DrawTextureEx(assets.bishop_black, pos, 0.0, scale, WHITE);
            break;

        case p_knight:
            if (friendly)
                DrawTextureEx(assets.knight_white, pos, 0.0, scale, WHITE);
            else
                DrawTextureEx(assets.knight_black, pos, 0.0, scale, WHITE);
            break;

        default:
            printf("error: out of range");
            exit(1);
    }
}

void draw_board(Game &game)
{
    // square size
    int w = settings.height / BOARD_SIZE / 1.5;
    int h = settings.height / BOARD_SIZE / 1.5;

    // offsets
    int o_x = (settings.width - w * BOARD_SIZE) / 2;
    int o_y = (settings.height - h * BOARD_SIZE) / 2;

    // draw checker board
    for (int y = 0; y < BOARD_SIZE; y++)
    {
        for (int x = 0; x < BOARD_SIZE; x++)
        {
            int pos_x = x * w + o_x;
            int pos_y = y * h + o_y;
            Vector2 pos = {pos_x, pos_y};
            Color color = (x + y) % 2 ? BROWN : BEIGE;
            DrawRectangle(pos_x, pos_y, w, h, color);
        }
    }

    // draw pieces
    for (int y = 0; y < BOARD_SIZE; y++)
    {
        for (int x = 0; x < BOARD_SIZE; x++)
        {
            Card* card = game.board[Location(x, y)];

            int pos_x = x * w + o_x;
            int pos_y = y * h + o_y;
            Vector2 pos = {pos_x, pos_y};

            if (card->state.is_active)
            {
                draw_piece(card->piece, pos, !card->state.owner_id);

                char attack [4];
                char health [4];

                sprintf(attack, "%i", card->attack);
                sprintf(health, "%i", card->health);

                Color color = card->state.owner_id ? WHITE : BLACK;
                pos.y += 40; DrawTextEx(assets.font, attack, pos, 25, 0, MAROON);
                pos.x += 40; DrawTextEx(assets.font, health, pos, 25, 0, DARKGREEN);
            }
        }
    }
}

int main(void)
{
    settings.height = 768;
    settings.width = 1024;

    InitWindow(settings.width, settings.height, "Chaosland");
    SetWindowSize(settings.width, settings.height);
    SetWindowMaxSize(settings.width, settings.height);

    load_textures();

    // TODO remove
    pcg32_random_t rng;
    pcg32_srandom_r(&rng, get_seed(), get_seed());
    Game game;
    Card card;
    card.state.is_active = true;
    card.state.owner_id = 0;
    card.body.hook       = pcg32_boundedrand_r(&rng, 9);
    card.body.action     = pcg32_boundedrand_r(&rng, 24);
    card.body.selector   = pcg32_boundedrand_r(&rng, 24);
    card.body.parameter  = pcg32_boundedrand_r(&rng, 24);
    card.body.collection = pcg32_boundedrand_r(&rng, 7);
    card.body.flip       = pcg32_boundedrand_r(&rng, 1);
    card.attack          = pcg32_boundedrand_r(&rng, 9) + 1;
    card.health          = pcg32_boundedrand_r(&rng, 9) + 1;
    card.cost            = pcg32_boundedrand_r(&rng, 9) + 1;
    card.piece           = pcg32_boundedrand_r(&rng, 3) + 1;
    game.board.set(Location(3, 3), card);

    while (!WindowShouldClose()) {
        BeginDrawing();
            ClearBackground(RAYWHITE);
            //draw_board(game);
            draw_card(card, 100, 100);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
