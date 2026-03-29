#ifndef GAME_H
#define GAME_H

#include <pcg.h>
#include "config.hpp"
#include "card.hpp"

struct Seed {
    uint64_t seq;
    uint64_t state;
};

struct Cell {
    bool active;
    int enchant;
    int count;
};

template <class T>
struct LocMap {
    T array [BOARD_SIZE * BOARD_SIZE];

    T* operator[](Location loc)
    {
        return &array[loc.y * BOARD_SIZE + loc.x];
    }

    void set(Location loc, T item)
    {
        array[loc.y * BOARD_SIZE + loc.x] = item;
    }

    void move(Location orig, Location dest)
    {
        array[dest.y * BOARD_SIZE + dest.x] =
            array[orig.y * BOARD_SIZE + orig.x];
        array[orig.y * BOARD_SIZE + orig.x].state.is_active = false;
    }
};

struct Table {
    Card* king;
    char  mana;
    char  mana_max;
    char  time_left; // TODO short not char
    char  spell_power;
    char  fatique_dmg;
    char  ban_counter;
    bool  king_placed;
    char  card_choices;
    char  deck_count [DECK_SIZE];
    Card  deck       [DECK_SIZE];
    Card  hand  [HAND_MAX];
    Card  grave [GRAVE_MAX];
    int   n_draws;
    int   hand_size;
    int   grave_size;

    void serialize(char* s, unsigned short &i);
    void unserialize(char* s, unsigned short &i);
    Table () {};
};

struct Game {
    Table         tables [PLAYERS_MAX];
    bool          banned [DECK_SIZE];
    LocMap<Cell>  cells;
    LocMap<Card>  board;
    char          turns;
    char          turn_id;
    char*         moves;
    Seed          seed;

    bool choose_card(int pid, int index);
    bool ban_card(int pid, int index);
    bool end_turn(int pid, int oid);
    bool attack(int pid, Location attacker, Location target);
    bool move(Location attacker, Location target);
    bool creature_move(int pid, Location attacker, Location target);
    bool play_from_hand(int pid, int index, Location dest);
    bool king_choose(int pid, Location loc);

    void draw(int pid);
    void trigger(int hook_id, Card* caller);
    void spawn(Card card, Location loc, bool summon);
    void damage(Card* attacker, Card* target, int n, bool spell, bool back);
    Game (int time_left, Seed iseed);
    Game () {};

    bool is_king_move(Location loc1, Location loc2);
    bool is_rook_move(Location loc1, Location loc2);
    bool is_bishop_move(Location loc1, Location loc2);
    bool is_queen_move(Location loc1, Location loc2);
    bool is_knight_move(Location loc1, Location loc2);
    bool is_path(Location loc1, Location loc2);

    unsigned short serialize(char* s, int pid);
    void unserialize(char* s);
};

#endif
