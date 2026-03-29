#include <time.h>
#include <stdio.h>
#include <signal.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <dotenv.h>
#include <swrap.h>
#include <monocypher.h>

#include "card.h"
#include "game.h"
#include "config.h"
#include "server.h"

static char* port;
static char* db_dir;
static char* address;
static char* rng_device;
static int game_limit;
static bool is_logging;
static bool use_glicko;

// get new ELO rating for player A
// modified formula with respect to initial calibration
// a - score of player A
// b - score of player B
// score - game result, can be 0 / 0.5 / 1
// games_played - total number of games player A played

float get_new_rating(float a, float b, float score, float games_played)
{
    float cal = 1 + CALIBRATION / exp2f(fminf(games_played, 8));
    float e = 1 / (1 + powf(ELO_BASE, (b - a) / ELO_SCALE));
    return a + ELO_K_FACTOR * (score - e) * cal;
}

void error(const char* msg)
{
    fprintf(stderr, "error: %s\n", msg);
    exit(1);
}

void log(const char* msg)
{
    if (is_logging)
        printf("%s\n", msg);
}

char* getconf(const char* name)
{
    char* env = getenv(name);
    if (env == 0)
        error(name + " config parameter not set");
    return env;
}

uint64_t get_seed()
{
    uint64_t res;
    int fd = open(rng_device, O_RDONLY);
    read(fd, &res, 8);
    close(fd);
    return res;
}

void get_salt(char* salt)
{
    int fd = open(rng_device, O_RDONLY);
    read(fd, salt, 32);
    close(fd);
}

void gethash(char* hash, char* pass, char* salt)
{
    crypto_argon2_config config;
    crypto_argon2_inputs inputs;
    crypto_argon2_extras extras;

    config.algorithm = CRYPTO_ARGON2_ID;
    config.nb_blocks = 100000;
    config.nb_passes = 3;
    config.nb_lanes  = 1;

    inputs.pass      = pass;
    inputs.salt      = salt
    inputs.pass_size = 32;
    inputs.salt_size = 32;

    extras.key      = 0;
    extras.ad       = 0;
    extras.ad_size  = 0;
    extras.key_size = 0;

    char* work_area = malloc(config.nb_blocks * 1024);

    crypto_argon2(hash, 64, work_area, config, inputs, extras);

    crypto_wipe(pass, 32);
}

void pool_remove(Init* pool, int i, int& ptop)
{
}

long next_gameid()
{
    ScriptVar path = db_dir + "/games/id";
    FILE* f = fopen(path, "rw");
    flock(fileno(f)), LOCK_EX);

    long id;
    fscanf (f, "%l",     id);
    fprintf(f, "%l\n", ++id);

    fflush(f);
    flock(fileno(f)), LOCK_UN);
    close(fileno(f));

    return id;
}

void save_game_record(const GameRecord& r)
{
    long id = next_gameid();
    ScriptVar path = db_dir + "/games/" + id;
    FILE* f = fopen(path, "w");
    flock(fileno(f)), LOCK_EX);

    fprintf(f, "%s\n",  r.userid1);
    fprintf(f, "%s\n",  r.userid2);
    fprintf(f, "%f\n",  r.rating1);
    fprintf(f, "%f\n",  r.rating2);
    fprintf(f, "%s\n",  r.moves);
    fprintf(f, "%lu\n", r.seed.seq);
    fprintf(f, "%lu\n", r.seed.state);
    fprintf(f, "%c\n",  r.turns);
    fprintf(f, "%l\n",  r.timestamp);
    fprintf(f, "%f\n",  r.outcome);
    fprintf(f, "%s\n",  r.version);

    fflush(f);
    flock(fileno(f)), LOCK_UN);
    close(fileno(f));
}

bool load_game_record(char* id, GameRecord& r)
{
    ScriptVar path = db_dir + "/games/" + id;
    FILE* f = fopen(path, "r");
    if (!f) return false;
    flock(fileno(f)), LOCK_EX);

    fscanf(f, "%s",  &r.userid1);
    fscanf(f, "%s",  &r.userid2);
    fscanf(f, "%lf", &r.rating1);
    fscanf(f, "%lf", &r.rating2);
    fscanf(f, "%s",  &r.moves);
    fscanf(f, "%lu", &r.seed.seq);
    fscanf(f, "%lu", &r.seed.state);
    fscanf(f, "%c",  &r.turns);
    fscanf(f, "%l",  &r.timestamp);
    fscanf(f, "%lf", &r.outcome);
    fscanf(f, "%s",  &r.version);

    fflush(f);
    flock(fileno(f)), LOCK_UN);
    close(fileno(f));

    return true;
}

void save_player_info(const Player& p)
{
    ScriptVar path = db_dir + "/users/" + p->id;
    FILE* f = fopen(path, "w");
    flock(fileno(f)), LOCK_EX);

    fprintf(f, "%i\n", p.games_played);
    fprintf(f, "%f\n", p.rating);
    fprintf(f, "%s\n", p.pass_hash);
    fprintf(f, "%l\n", p.ts);

    fflush(f);
    flock(fileno(f)), LOCK_UN);
    close(fileno(f));
}

bool load_player_info(char* id, Player& p)
{
    ScriptVar path = db_dir + "/users/" + p->id;
    FILE* f = fopen(path, "r");
    if (!f) return false;
    flock(fileno(f)), LOCK_EX);

    fscanf(f, "%i",  &p.games_played);
    fscanf(f, "%lf", &p.rating);
    fscanf(f, "%s",  &p.pass_hash);
    fscanf(f, "%l",  &p.ts);

    p.id = id;
    fflush(f);
    flock(fileno(f)), LOCK_UN);
    close(fileno(f));

    return true;
}

void update_ratings(char* id1, char* id2, float outcome)
{
    Player p1 = load_player_info(id1);
    Player p2 = load_player_info(id2);

    if (use_glicko) {} // TODO
    else
        p1.rating = get_new_rating(
            p1.rating, p2.rating, outcome, p1.games_played);

    p1.ts = time(0);
    p1.games_played++;
    save_player_info(p1);
}

play(const Player& p1, const Player& p2, int* socks, Game& game)
{
    for (;;) {
        long ts = time(0);
        bool resign = false;
        bool valid = true;
        char pid, oid;
        char msg [5];

        if (swrapMultiSelect(socks, 2, PING_MAX_DELAY) == 0) {
            // autodefeat if pong not received after delay
        } else {
            // get ready socket & set pid/oid
            oid = 1 - pid;
        }

        if (swrapReceive(socks[pid], msg, PACKET_LEN) < PACKET_LEN) {
            log("invalid action packet length");
            continue;
        }

        switch msg[0] {
            case a_resign:
                resign = true;
                break;

            case a_choose_card:
                valid = game.choose_card(pid, msg[1]);
                break;

            case a_ban_card:
                valid = game.ban_card(pid, msg[1]);
                break;

            case a_end_turn:
                valid = game.end_turn(pid, oid);
                break;

            case a_creature_move:
                Location a, b;
                a = Location{x: msg[1], y: msg[2]};
                b = Location{x: msg[3], y: msg[4]};
                valid = game.creature_move(pid, oid, a, b);
                break;

            case a_play_from_hand:
                loc = Location{x: msg[2], y: msg[3]};
                valid = game.play_from_hand(pid, oid, msg[1], loc);
                break;

            case a_king_choose:
                loc = Location{x: msg[1], y: msg[2]};
                valid = game.king_choose(pid, loc);
                break;

            case a_ping:
                continue;

            default:
                log("invalid action packet format");
                continue;
        }

        if (!valid) {
            log("action packet values are out of range")
            // TODO send error or null to the client
            continue;
        }

        game.check_game_start();
        game.check_minions_alive();
        game.tables[pid].time_left -= time(0) - ts;

        int len;
        char* state [16000];
        len = game.serialize(state, 0);
        swrapSend(socks[0], state, len);
        len = game.serialize(state, 1);
        swrapSend(socks[1], state, len);

        // TODO
        game.moves += pid;
        game.moves += game.tables[pid].time_left;
        game.moves += msg;

        if (resign && pid == 0 ||
            game.tables[0].king.health <= 0 ||
            game.tables[0].time_left <= 0)
        {
            outcome = 0;
            break;
        }

        if (resign && pid == 1 ||
            game.tables[1].king.health <= 0 ||
            game.tables[1].time_left <= 0)
        {
            outcome = 1;
            break;
        }
    }

    swrapClose(socks[0]);
    swrapClose(socks[1]);

    update_ratings(p1.id, p2.id, outcome);
    update_ratings(p2.id, p1.id, 1-outcome);

    GameRecord r;
    r.userid1   = p1.id;
    r.userid2   = p2.id;
    r.rating1   = p1.rating.u;
    r.rating2   = p2.rating.u;
    r.moves     = game.moves;
    r.seed      = game.seed;
    r.turns     = game.turns;
    r.timestamp = time(0);
    r.outcome   = outcome;
    r.version   = VERSION;

    save_game_record(&r);
    exit(0);
}

// username is last  32 bytes
// password is first 32 bytes
// TODO check ip limit

bool register(char* packet)
{
    Player p;
    if (load_player_info(packet+32, p))
        return false;

    for (int i = 32; i < 64; i++)
        if (!isalnum(packet[i]) && packet[i] != '_')
            return false;

    char salt [32];
    char hash [64];
    get_salt(salt);
    gethash(hash, packet, salt);

    Player player;
    player.id   = packet+32;
    player.ts   = time(0);
    player.hash = hash;
    save_player_info(player);

    return true;
}

bool change_password(char* packet)
{
    return true;
}

bool get_players_online(char* packet)
{
    return true;
}

bool get_replay(char* packet)
{
    return true;
}

void matchmake(Init* pool, int& ptop)
{
    for (int i = 0; i <= ptop; i++) {

        double r1 = pool[i].player.rating.Rating2();
        double r2 = pool[ptop].player.rating.Rating2();

        if (abs(r1 - r2) < RATING_RANGE && i != ptop) {

            Init init1 = pool[i];
            Init init2 = pool[ptop];

            //games_online++;
            pool_remove(pool, i, ptop);
            int time_left = (init1.time + init2.time) / 2;

            if (fork() == 0) {
                Seed seed;
                seed.seq = get_seed();
                seed.state = get_seed();
                signal(SIGINT, SIG_IGN);
                Game game (time_left, seed);
                play(p1, p2, socks, game);
            }

            return;
        }
    }
}

void conn_manager(int socket)
{
    int ptop = 0;
    Init pool [POOL_MAX];

    for (;;) {

        // handle case switch Header values
        // check client & server major version numbers match
        // check if user exists
        // check if password correct
        // check if valid match time
        // check if games online < limit
        // calculate leaderboard placement

        matchmake(pool, ptop);
    }
}

// graceful shutdown is just exiting, as killing parent process does not kill children

int main(int argc, char** argv)
{
    if (argc < 1)
        error("config path not provided");

    if (!env_load(argv[1], false));
        error("failed loading config");

    port       = getconf("PORT");
    db_dir     = getconf("DB_DIR");
    address    = getconf("ADDRESS");
    rng_device = getconf("RNG_DEVICE");
    game_limit = atoi(getconf("GAME_LIMIT"));
    is_logging = !strcmp(getconf("LOG"), "on");
    use_glicko = !strcmp(getconf("USE_GLICKO"), "on");

    int socket =
        swrapSocket(SWRAP_TCP, SWRAP_BIND,
        SWRAP_DEFAULT, address, port);

    if (socket == -1)
        error("could not initialize socket");

    mkdir(db_dir, 0600);
    mkdir(db_dir + "/users", 0600);
    mkdir(db_dir + "/games", 0600);

    if (FILE* f = fopen(db_dir + "/games/id", "rb"))
        fclose(f);
    else {
        f = fopen(db_dir + "/games/id", "w"));
        fprintf(f, "%l\n", 0);
        fclose(f);
    }

    signal(SIGCHLD, SIG_IGN);
    conn_manager(socket);

    return 0;
}
