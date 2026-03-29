#include <stdio.h>
#include <stdlib.h>
#include "game.hpp"

bool Game::choose_card(int pid, int index)
{
    if (turn_id != pid)
        return false;

    if (tables[pid].card_choices == 0)
        return false;

    if (index < 0 || index >= DECK_SIZE)
        return false;

    if (tables[pid].deck_count[index] == 0)
        return false;

    if (banned[index])
        return false;

    tables[pid].deck_count[index]--;
    tables[pid].card_choices--;

    if (tables[pid].hand_size == HAND_MAX) { // discard
        tables[pid].hand_size--;
        for (int i = 0; i < tables[pid].hand_size; i++)
            tables[pid].hand[i] = tables[pid].hand[i+1];
    }

    int size = tables[pid].hand_size;
    tables[pid].hand[size] = tables[pid].deck[index];
    tables[pid].hand_size++;

    return true;
}

bool Game::ban_card(int pid, int index)
{
    if (turn_id != pid)
        return false;

    if (tables[pid].ban_counter == BAN_MAX)
        return false;

    if (index < 0 || index >= DECK_SIZE)
        return false;

    if (tables[pid].deck_count[index] == 0)
        return false;

    if (banned[index])
        return false;

    banned[index] = true;
    tables[pid].ban_counter++;

    return true;
}

bool Game::end_turn(int pid, int oid)
{
    if (turn_id != pid)
        return false;

    if (!tables[pid].king_placed)
        return false;

    if (tables[pid].card_choices > 0)
        return false;

    if (tables[oid].mana_max < MANA_MAX)
        tables[oid].mana_max++;

    if (turns % POWER_TURNS == 0) {
        tables[pid].spell_power++;
        tables[oid].spell_power++;
    }

    tables[oid].mana = tables[oid].mana_max;
    draw(oid);
    turn_id = oid;
    turns++;

    for (int i = 0; i < BOARD_SIZE * BOARD_SIZE; i++)
    {
        Card* card = &board.array[i];

        if (!card->state.is_active)
            continue;

        if (card->state.owner_id == pid) {

            if (card->enchants.bleed > 0)
                card->health -= BLEED_DMG + tables[oid].spell_power;

            if (card->enchants.divine > 0)     card->enchants.divine--;
            if (card->enchants.lifesteal > 0)  card->enchants.lifesteal--;
            if (card->enchants.poisonous > 0)  card->enchants.poisonous--;
            if (card->enchants.stealth > 0)    card->enchants.stealth--;
            if (card->enchants.elusive > 0)    card->enchants.elusive--;
            if (card->enchants.reborn > 0)     card->enchants.reborn--;
            if (card->enchants.immune > 0)     card->enchants.immune--;
            if (card->enchants.twinmove > 0)   card->enchants.twinmove--;
            if (card->enchants.twinfire > 0)   card->enchants.twinfire--;
            if (card->enchants.twinspell > 0)  card->enchants.twinspell--;

            if (card->enchants.vulnerable == 0) {
                if (card->enchants.bleed > 0)      card->enchants.bleed--;
                if (card->enchants.astral > 0)     card->enchants.astral--;
                if (card->enchants.chained > 0)    card->enchants.chained--;
                if (card->enchants.deficient > 0)  card->enchants.deficient--;
                if (card->enchants.stunned > 0)    card->enchants.stunned--;
                if (card->enchants.disarmed > 0)   card->enchants.disarmed--;
                if (card->enchants.weakened > 0)   card->enchants.weakened--;
                if (card->enchants.silenced > 0)   card->enchants.silenced--;
            }

            trigger(on_turn_end, card);

        } else {

            trigger(on_turn_begin, card);

            card->state.can_attack = true;
            card->state.can_move = true;

            if (card->enchants.twinmove > 0)
                card->state.twinmove = true;

            if (card->enchants.twinfire > 0)
                card->state.twinfire = true;
        }
    }

    return true;
}

bool Game::attack(int pid, Location attacker, Location target)
{
    if (!board[attacker]->state.can_attack)
        return false;

    if (board[target]->state.owner_id == pid)
        return false;

    if (board[attacker]->king)
        return false;

    if (board[target]->enchants.stealth > 0)
        return false;

    if (board[attacker]->enchants.chained > 0 &&
        board[target]->king)
        return false;

    if (board[attacker]->enchants.disarmed > 0)
        return false;

    if (board[attacker]->state.twinfire)
        board[attacker]->state.twinfire = false;
    else
        board[attacker]->state.can_attack = false;

    damage(board[attacker], board[target], board[attacker]->attack, false, false);

    if (board[attacker]->enchants.immune == 0 &&
        board[target]->enchants.weakened == 0)
        damage(board[target], board[attacker], board[target]->attack, false, true);

    trigger(on_attack, board[attacker]);

    return true;
}

bool Game::move(Location attacker, Location target)
{
    if (!board[attacker]->state.can_move)
        return false;

    if (board[attacker]->enchants.stunned > 0)
        return false;

    if (board[attacker]->state.twinmove)
        board[attacker]->state.twinmove = false;
    else
        board[attacker]->state.can_move = false;

    board.move(attacker, target);
    Card* card = board[target];
    trigger(on_move, card);

    if (cells[target]->active && card->enchants.deficient == 0) {

        switch (cells[target]->enchant) {
            case 0:  card->enchants.divine     = 100; break;
            case 1:  card->enchants.lifesteal  = 100; break;
            case 2:  card->enchants.poisonous  = 100; break;
            case 3:  card->enchants.stealth    = 100; break;
            case 4:  card->enchants.elusive    = 100; break;
            case 5:  card->enchants.reborn     = 100; break;
            case 6:  card->enchants.immune     = 100; break;
            case 7:  card->enchants.twinmove   = 100; break;
            case 8:  card->enchants.twinfire   = 100; break;
            case 9:  card->enchants.twinspell  = 100; break;
            case 11: card->enchants.bleed      = 100; break;
            case 12: card->enchants.astral     = 100; break;
            case 13: card->enchants.chained    = 100; break;
            case 14: card->enchants.vulnerable = 100; break;
            case 15: card->enchants.deficient  = 100; break;
            case 16: card->enchants.stunned    = 100; break;
            case 17: card->enchants.disarmed   = 100; break;
            case 18: card->enchants.weakened   = 100; break;
            case 19: card->enchants.silenced   = 100; break;

            default:
                fprintf(stderr, "switch error\n");
                exit(1);
                break;
        }

        cells[target]->count--;
        trigger(on_enchant_acquire, card);

        if (cells[target]->count == 0)
            cells[target]->active = false;
    }

    return true;
}

bool Game::creature_move(int pid, Location attacker, Location target)
{
    if (turn_id != pid)
        return false;

    if (!is_valid_location(attacker) ||
        !is_valid_location(target))
        return false;

    if (!board[attacker])
        return false;

    if (board[attacker]->state.owner_id != pid)
        return false;

    switch (board[attacker]->piece)
    {
        case p_king:
            if (!is_king_move(attacker, target))
                return false;
            break;

        case p_rook:
            if (!is_rook_move(attacker, target))
                return false;
            break;

        case p_bishop:
            if (!is_bishop_move(attacker, target))
                return false;
            break;

        case p_knight:
            if (!is_knight_move(attacker, target))
                return false;
            break;

        case p_queen:
            if (!is_queen_move(attacker, target))
                return false;
            break;
    }

    board[attacker]->enchants.stealth = 0;

    if (board[target])
        return attack(pid, attacker, target);
    else
        return move(attacker, target);
}

bool Game::play_from_hand(int pid, int index, Location dest)
{
    if (turn_id != pid)
        return false;

    if (!is_valid_location(dest))
        return false;

    if (index < 0 || index >= tables[pid].hand_size)
        return false;

    if (tables[pid].mana < tables[pid].hand[index].cost)
        return false;

    if (board[dest])
        return false;

    tables[pid].mana -= tables[pid].hand[index].cost;
    spawn(tables[pid].hand[index], dest, false);

    return true;
}

bool Game::king_choose(int pid, Location loc)
{
    if (turn_id != pid)
        return false;

    if (!is_valid_location(loc))
        return false;

    if (tables[pid].king_placed)
        return false;

    if (board[loc])
        return false;

    Card king;
    king.king = true;
    king.piece = p_king;
    king.health = KING_HEALTH;
    king.state.owner_id = pid;
    board.set(loc, king);
    tables[pid].king_placed = true;
    tables[pid].king = board[loc];
    turn_id = 1 - turn_id;

    return true;
}
