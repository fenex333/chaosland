#ifndef SERVER_H
#define SERVER_H

enum Header {
    h_play,
    h_register,
    h_passupd,
    h_online,
    h_replay,
};

enum Action {
    a_resign,
    a_choose_card,
    a_ban_card,
    a_end_turn,
    a_creature_move,
    a_play_from_hand,
    a_king_choose,
    a_ping,
};

struct Init {
    Player player;
    int time;
};

struct Player {
    char*  id;
    float rating;
    int games_played;  // total number of games played
    time_t ts;         // last played timestamp
    char*  hash;       // password hash
};

struct GameRecord {
    char*    userid1;
    char*    userid2;
    double   rating1;
    double   rating2;
    char*    moves;
    Seed     seed;
    char     turns;
    long     timestamp;
    double   outcome;
    char*    version;
};

#endif
