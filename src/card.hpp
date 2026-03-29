#ifndef CARD_H
#define CARD_H

#include <pcg.h>

struct Location {
    char x;
    char y;

    Location () {}

    Location(char x_, char y_)
    {
        x = x_;
        y = y_;
    }
};

struct State {
    int  owner_id;
    bool is_active;
    bool can_attack;
    bool can_move;
    bool twinmove;
    bool twinfire;
};

struct Body {
    int hook;
    int action;
    int selector;
    int parameter;
    int collection;
    int flip;
};

enum Hook {
    on_spawn,
    on_death,
    on_turn_begin,
    on_turn_end,
    on_attack,
    on_move,
    on_damage_received,       // ignores back damage
    on_friendly_king_damage,
    on_enemy_king_damage,
    on_enchant_acquire        // ignores spell acquire (maybe)
};

struct Enchants {
    char divine;     // ignore first damage this gets
    char lifesteal;  // heal king based on damage dealt
    char poisonous;  // every attack is deadly (except for kings)
    char stealth;    // cannot be manually targeted until it attacks or moves
    char elusive;    // cannot be targeted by enemy trigger actions
    char reborn;     // after death, ressurects with 1 hp
    char immune;     // dont get back damage while attacking
    char twinmove;   // can move twice per turn
    char twinfire;   // can attack twice per turn
    char twinspell;  // action triggers twice

    char bleed;      // bleeds X every turn
    char astral;     // king gets damage that this gets
    char chained;    // can't attack enemy king
    char vulnerable; // curses stay forever
    char deficient;  // can't take enchants (both from board and spells)
    char stunned;    // cant move
    char disarmed;   // cant attack
    char weakened;   // does not deal back damage
    char silenced;   // action is disabled
};

enum Piece {
    p_king,
    p_queen,
    p_rook,
    p_bishop,
    p_knight
};

struct Card {
    bool     king;
    Body     body;
    State    state;
    Enchants enchants;
    int      piece;
    int      cost;
    int      attack;
    int      health;
    int      orig_id;

    Card () {}
    Card (pcg32_random_t* rng);
    void serialize(char* s, unsigned short &i);
    void unserialize(char* s, unsigned short &i);

    void add_divine(int n);
    void add_lifesteal(int n);
    void add_poisonous(int n);
    void add_stealth(int n);
    void add_elusive(int n);
    void add_reborn(int n);
    void add_immune(int n);
    void add_twinmove(int n);
    void add_twinfire(int n);
    void add_twinspell(int n);
    void add_bleed(int n);
    void add_astral(int n);
    void add_chained(int n);
    void add_vulnerable(int n);
    void add_deficient(int n);
    void add_stunned(int n);
    void add_disarmed(int n);
    void add_weakened(int n);
    void add_silenced(int n);
};

bool is_valid_location(Location loc);

#endif
