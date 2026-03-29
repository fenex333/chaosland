#include <math.h>
#include "card.hpp"
#include "config.hpp"
#include "game.hpp"

// pass a collection of integers representing probabilities
// sum of all elements accounts for a probability of 1
// returns an integer representing the index of a winner probability

int predict(pcg32_random_t* rng, int* arr, int sz)
{
    int sum = 0;
    int cumulative = 0;

    for (int i = 0; i < sz; i++)
        sum += arr[i];

    int n = pcg32_boundedrand_r(rng, sum);

    for (int i = 0; i < sz; i++) {
        cumulative += arr[i];
        if (cumulative >= n)
            return i;
    }

    return -1;
}

int abs(int n)
{
    if (n < 0)
        return -n;
    return n;
}

int min(int x, int y)
{
    if (x < y)
        return x;
    return y;
}

int max(int x, int y)
{
    if (x > y)
        return x;
    return y;
}

bool is_valid_location(Location loc)
{
    return loc.x >= 0 && loc.x < BOARD_SIZE &&
           loc.y >= 0 && loc.y < BOARD_SIZE;
}

bool Game::is_king_move(Location loc1, Location loc2)
{
    return abs(loc2.x-loc1.x) <= 1 && abs(loc2.y-loc1.y) <= 1;
}

bool Game::is_rook_move(Location loc1, Location loc2)
{
    return (loc1.x == loc2.x || loc1.y == loc2.y) && is_path(loc1, loc2);
}

bool Game::is_bishop_move(Location loc1, Location loc2)
{
    return abs(loc2.x-loc1.x) == abs(loc2.y-loc1.y) && is_path(loc1, loc2);
}

bool Game::is_queen_move(Location loc1, Location loc2)
{
    return is_rook_move(loc1, loc2) || is_bishop_move(loc1, loc2);
}

bool Game::is_knight_move(Location loc1, Location loc2)
{
    return (abs(loc2.x-loc1.x) == 1 && abs(loc2.y-loc1.y) == 2) ||
           (abs(loc2.x-loc1.x) == 2 && abs(loc2.y-loc1.y) == 1);
}

bool Game::is_path(Location loc1, Location loc2)
{
    int x     = min(loc1.x, loc2.x);
    int y     = min(loc1.y, loc2.y);
    int x_max = max(loc1.x, loc2.x);
    int y_max = max(loc1.y, loc2.y);

    while (x < x_max || y < y_max)
    {
        if (x < x_max)
            x++;

        if (y < y_max)
            y++;

        if (board[Location(x, y)])
            return false;
    }

    return true;
}

void Card::add_divine(int n)
{
    if (enchants.deficient == 0)
        enchants.divine += n;
}

void Card::add_lifesteal(int n)
{
    if (enchants.deficient == 0)
        enchants.lifesteal += n;
}

void Card::add_poisonous(int n)
{
    if (enchants.deficient == 0)
        enchants.poisonous += n;
}

void Card::add_stealth(int n)
{
    if (enchants.deficient == 0)
        enchants.stealth += n;
}

void Card::add_elusive(int n)
{
    if (enchants.deficient == 0)
        enchants.elusive += n;
}

void Card::add_reborn(int n)
{
    if (enchants.deficient == 0)
        enchants.reborn += n;
}

void Card::add_immune(int n)
{
    if (enchants.deficient == 0)
        enchants.immune += n;
}

void Card::add_twinmove(int n)
{
    if (enchants.deficient == 0)
        enchants.twinmove += n;
}

void Card::add_twinfire(int n)
{
    if (enchants.deficient == 0)
        enchants.twinfire += n;
}

void Card::add_twinspell(int n)
{
    if (enchants.deficient == 0)
        enchants.twinspell += n;
}

void Card::add_bleed(int n)
{
    enchants.bleed += n;
}

void Card::add_astral(int n)
{
    enchants.astral += n;
}

void Card::add_chained(int n)
{
    enchants.chained += n;
}

void Card::add_vulnerable(int n)
{
    enchants.vulnerable += n;
}

void Card::add_deficient(int n)
{
    enchants.deficient += n;
}

void Card::add_stunned(int n)
{
    enchants.stunned += n;
}

void Card::add_disarmed(int n)
{
    enchants.disarmed += n;
}

void Card::add_weakened(int n)
{
    enchants.weakened += n;
}

void Card::add_silenced(int n)
{
    enchants.silenced += n;
}

// We don't use constructor here, to not make it part og the Card class
// that way we avoid compilation of this file when building the client

Card::Card(pcg32_random_t* rng)
{
    float hook_w, action_w, selector_w,
          parameter_w, collection_w, piece_w;

    float hook_mult = 1;
    float action_mult = 1;
    float selector_mult = 1;
    float parameter_mult = 1;
    float collection_mult = 1;
    float attack_mult = 1;
    float health_mult = 1;
    float piece_mult = 1;

    body.hook       = pcg32_boundedrand_r(rng, 9);
    body.action     = pcg32_boundedrand_r(rng, 24);
    body.selector   = pcg32_boundedrand_r(rng, 24);
    body.parameter  = pcg32_boundedrand_r(rng, 24);
    body.collection = pcg32_boundedrand_r(rng, 7);
    body.flip       = pcg32_boundedrand_r(rng, 1);
    attack          = pcg32_boundedrand_r(rng, 9) + 1;
    health          = pcg32_boundedrand_r(rng, 9) + 1;
    piece           = pcg32_boundedrand_r(rng, 3) + 1;

    switch (body.hook) {
    }

    switch (body.action) {
    }

    switch (body.selector) {
    }

    switch (body.parameter) {
    }

    switch (body.collection) {
    }

    switch (piece) {
    }

    float sum = hook_w * hook_mult +
                action_w * action_mult +
                selector_w * selector_mult +
                parameter_w * parameter_mult +
                collection_w * collection_mult +
                attack * attack_mult +
                health * health_mult +
                piece_w * piece_mult;

    cost = max(round(sum), MANA_MAX);

    // when copying or moving from deck,
    // replace deck collection with graveyard,
    // otherwise graveyard never appears

    switch (body.action) {
        case 5:
            if (body.collection == 4) // your deck
                body.collection = 8;  // your grave
            if (body.collection == 6) // opponent deck
                body.collection = 9;  // opponent grave
            break;

        case 6:
            if (body.collection == 4) // your deck
                body.collection = 8;  // your grave
            if (body.collection == 6) // opponent deck
                body.collection = 9;  // opponent grave
            break;

        case 7:
            if (body.collection == 4) // your deck
                body.collection = 8;  // your grave
            if (body.collection == 6) // opponent deck
                body.collection = 9;  // opponent grave
            break;

        case 8:
            if (body.collection == 4) // your deck
                body.collection = 8;  // your grave
            if (body.collection == 6) // opponent deck
                body.collection = 9;  // opponent grave
            break;

        default:
            break;
    }
}
