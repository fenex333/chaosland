#ifndef CONFIG_H
#define CONFIG_H

// for rating constants, see lib/glicko2/config.hpp

#define HAND_MAX       10
#define GRAVE_MAX      60
#define BOARD_SIZE     9
#define MANA_MAX       10
#define CELL_COUNT     15
#define CELLS_MAX      10
#define BAN_MAX        5
#define COPY_MAX       2
#define POOL_MAX       15
#define DRAW_LIMIT     30
#define DECK_SIZE      100
#define KING_HEALTH    30
#define PLAYERS_MAX    2
#define BLEED_DMG      1
#define KING_HP_KOMI   10
#define POWER_TURNS    6
#define PING_MAX_DELAY 60
#define MIN_MATCH_TIME 180     // 6 minutes, in seconds
#define MAX_MATCH_TIME 1800    // one hour, in seconds
#define DECAY_PERIOD   86400   // one day, in seconds (unused)
#define START_RATING   1500.0
#define RATING_RANGE   400.0
#define ELO_SCALE      400.0
#define ELO_BASE       10.0
#define ELO_K_FACTOR   32.0
#define CALIBRATION    16.0
#define VERSION        "0.1"
#define PACKET_LEN     5
#define IP_LIMIT       5
#define USE_ELO        0

#endif
