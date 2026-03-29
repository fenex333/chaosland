#include <string.h>
#include "card.hpp"
#include "game.hpp"

void Card::serialize(char* s, unsigned short &i)
{
    i++; s[i] = (char)king;
    i++; s[i] = (char)piece;
    i++; s[i] = (char)cost;
    i++; s[i] = (char)attack;
    i++; s[i] = (char)health;

    i++; s[i] = (char)body.flip;
    i++; s[i] = (char)body.hook;
    i++; s[i] = (char)body.action;
    i++; s[i] = (char)body.selector;
    i++; s[i] = (char)body.parameter;
    i++; s[i] = (char)body.collection;

    i++; s[i] = (char)state.owner_id;
    i++; s[i] = (char)state.is_active;
    i++; s[i] = (char)state.can_attack;
    i++; s[i] = (char)state.can_move;

    i++; s[i] = (char)enchants.divine;
    i++; s[i] = (char)enchants.lifesteal;
    i++; s[i] = (char)enchants.poisonous;
    i++; s[i] = (char)enchants.stealth;
    i++; s[i] = (char)enchants.elusive;
    i++; s[i] = (char)enchants.reborn;
    i++; s[i] = (char)enchants.immune;
    i++; s[i] = (char)enchants.twinmove;
    i++; s[i] = (char)enchants.twinfire;
    i++; s[i] = (char)enchants.twinspell;
    i++; s[i] = (char)enchants.bleed;
    i++; s[i] = (char)enchants.astral;
    i++; s[i] = (char)enchants.chained;
    i++; s[i] = (char)enchants.vulnerable;
    i++; s[i] = (char)enchants.deficient;
    i++; s[i] = (char)enchants.stunned;
    i++; s[i] = (char)enchants.disarmed;
    i++; s[i] = (char)enchants.weakened;
    i++; s[i] = (char)enchants.silenced;
}

void Card::unserialize(char* s, unsigned short &i)
{
    i++; king = s[i];
    i++; piece = s[i];
    i++; cost = s[i];
    i++; attack = s[i];
    i++; health = s[i];

    i++; body.flip = s[i];
    i++; body.hook = s[i];
    i++; body.action = s[i];
    i++; body.selector = s[i];
    i++; body.parameter = s[i];
    i++; body.collection = s[i];

    i++; state.owner_id = s[i];
    i++; state.is_active = s[i];
    i++; state.can_attack = s[i];
    i++; state.can_move = s[i];

    i++; enchants.divine = s[i];
    i++; enchants.lifesteal = s[i];
    i++; enchants.poisonous = s[i];
    i++; enchants.stealth = s[i];
    i++; enchants.elusive = s[i];
    i++; enchants.reborn = s[i];
    i++; enchants.immune = s[i];
    i++; enchants.twinmove = s[i];
    i++; enchants.twinfire = s[i];
    i++; enchants.twinspell = s[i];
    i++; enchants.bleed = s[i];
    i++; enchants.astral = s[i];
    i++; enchants.chained = s[i];
    i++; enchants.vulnerable = s[i];
    i++; enchants.deficient = s[i];
    i++; enchants.stunned = s[i];
    i++; enchants.disarmed = s[i];
    i++; enchants.weakened = s[i];
    i++; enchants.silenced = s[i];
}

void Table::serialize(char* s, unsigned short &i)
{
    i++; s[i] = (char)mana;
    i++; s[i] = (char)mana_max;
    i++; s[i] = (char)time_left;
    i++; s[i] = (char)spell_power;
    i++; s[i] = (char)fatique_dmg;
    i++; s[i] = (char)ban_counter;
    i++; s[i] = (char)king_placed;
    i++; s[i] = (char)card_choices;
    i++; s[i] = (char)n_draws;
    i++; s[i] = (char)hand_size;
    i++; s[i] = (char)grave_size;

    for (int j = 0; j < DECK_SIZE; j++) {
        i++;
        s[i] = deck_count[j];
    }

    for (int j = 0; j < DECK_SIZE; j++)
        deck[j].serialize(s, i);

    for (int j = 0; j < hand_size; j++)
        hand[j].serialize(s, i);

    for (int j = 0; j < grave_size; j++)
        grave[j].serialize(s, i);
}

void Table::unserialize(char* s, unsigned short &i)
{
    i++; mana = s[i];
    i++; mana_max = s[i];
    i++; time_left = s[i];
    i++; spell_power = s[i];
    i++; fatique_dmg = s[i];
    i++; ban_counter = s[i];
    i++; king_placed = s[i];
    i++; card_choices = s[i];
    i++; n_draws = s[i];
    i++; hand_size = s[i];
    i++; grave_size = s[i];

    for (int j = 0; j < DECK_SIZE; j++) {
        i++;
        deck_count[j] = s[i];
    }

    for (int j = 0; j < DECK_SIZE; j++)
        deck[j].unserialize(s, i);

    for (int j = 0; j < hand_size; j++)
        hand[j].unserialize(s, i);

    for (int j = 0; j < grave_size; j++)
        grave[j].unserialize(s, i);
}

unsigned short Game::serialize(char* s, int pid)
{
    int oid = 1 - pid;
    unsigned short i = 2;

    i += 8; memcpy(s, &seed.seq, 8);
    i += 8; memcpy(s, &seed.state, 8);

    for (int j = 0; j < BOARD_SIZE * BOARD_SIZE; j++) {
        i++; s[i] = (char)cells.array[j].active;
        i++; s[i] = (char)cells.array[j].enchant;
        i++; s[i] = (char)cells.array[j].count;
    }

    for (int j = 0; j < BOARD_SIZE * BOARD_SIZE; j++) {
        i++;
        board.array[j].serialize(s, i);
    }

    for (int j = 0; j < DECK_SIZE; j++) {
        i++;
        s[i] = banned[j];
    }

    i++; s[i] = turns;
    i++; s[i] = turn_id;

    tables[pid].serialize(s, i);
    tables[oid].serialize(s, i);

    memcpy(s, &i, 2);

    return i;
}

void Game::unserialize(char* s)
{
    unsigned short i = 2;

    i += 8; memcpy(&seed.seq, s, 8);
    i += 8; memcpy(&seed.state, s, 8);

    for (int j = 0; j < BOARD_SIZE * BOARD_SIZE; j++) {
        i++; cells.array[j].active = s[i];
        i++; cells.array[j].enchant = s[i];
        i++; cells.array[j].count = s[i];
    }

    for (int j = 0; j < BOARD_SIZE * BOARD_SIZE; j++) {
        i++;
        board.array[j].unserialize(s, i);
    }

    for (int j = 0; j < DECK_SIZE; j++) {
        i++;
        banned[j] = s[i];
    }

    i++; turns = s[i];
    i++; turn_id = s[i];

    tables[0].unserialize(s, i);
    tables[1].unserialize(s, i);
}
