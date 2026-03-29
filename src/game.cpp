#include "game.hpp"

Game::Game(int time_left, Seed iseed)
{
    int cell_count;
    turns = 0;
    this->seed = iseed;
    pcg32_random_t rng;
    pcg32_srandom_r(&rng, seed.state, seed.seq);

    tables[0].time_left = time_left;
    tables[1].time_left = time_left;

    tables[0].n_draws = DRAW_LIMIT;
    tables[1].n_draws = DRAW_LIMIT;

    if (pcg32_boundedrand_r(&rng, 2))
        turn_id = 0;
    else
        turn_id = 1;

    tables[1-turn_id].king->health += KING_HP_KOMI; // TODO null pointer

    while (cell_count < CELLS_MAX) { // TODO fix no stealth in cells
        Cell cell;
        Location loc;

        loc.x = pcg32_boundedrand_r(&rng, BOARD_SIZE);
        loc.y = pcg32_boundedrand_r(&rng, BOARD_SIZE);

        if (cells[loc]->active)
            continue;

        cell.active = true;
        cell.count = pcg32_boundedrand_r(&rng, CELL_COUNT-1) + 1;
        cell.enchant = pcg32_boundedrand_r(&rng, 9); // TODO fix raw literal

        cells.set(loc, cell);
        cell_count++;
    }

    for (int i = 0; i < DECK_SIZE; i++) {
        Card card (&rng);
        card.orig_id = i;
        banned[i] = false;

        for (int j = 0; j < PLAYERS_MAX; j++) {
            tables[j].deck[i] = card;
            tables[j].deck_count[i] = COPY_MAX;
        }
    }
}

void Game::check_minions_alive()
{
    for (int i = 0; i < BOARD_SIZE * BOARD_SIZE; i++)
    {
        Card* card = board.array[i];

        if (card->state.is_active && !card->king && card->health <= 0)
        {
            int pid = card->state.owner_id;
            Card orig = deck[card->orig_id];
            tables[pid].grave.push(orig);
            trigger(on_death, card);
            card->state.is_active = false;

            if (card->enchants.reborn > 0) {
                card->enchants.reborn = 0;
                card->state.is_active = true;
                card->health = 1 + spell_power;
            }
        }
    }
}

void Game::remove_enchants(Card* card)
{
    card->enchants.divine = 0;
    card->enchants.lifesteal = 0;
    card->enchants.poisonous = 0;
    card->enchants.stealth = 0;
    card->enchants.elusive = 0;
    card->enchants.reborn = 0;
    card->enchants.immune = 0;
    card->enchants.twinmove = 0;
    card->enchants.twinfire = 0;
    card->enchants.twinspell = 0;
}

void Game::remove_curses(Card* card)
{
    card->enchants.bleed = 0;
    card->enchants.astral = 0;
    card->enchants.chained = 0;
    card->enchants.vulnerable = 0;
    card->enchants.deficient = 0;
    card->enchants.stunned = 0;
    card->enchants.disarmed = 0;
    card->enchants.weakened = 0;
    card->enchants.silenced = 0;
}

void Game::destroy(int collection, int index)
{
    switch (collection) {
        case 4:
            tables[pid].deck_count[index] = 0;
            break;

        case 5:
            tables[pid].hand_size--;
            for (int i = index; i < tables[pid].hand_size; i++)
                tables[pid].hand[i] = tables[pid].hand[i+1];
            break;

        case 6:
            tables[oid].deck_count[index] = 0;
            break;

        case 7:
            tables[oid].hand_size--;
            for (int i = index; i < tables[oid].hand_size; i++)
                tables[oid].hand[i] = tables[oid].hand[i+1];
            break;

        default:
            Card* target = &board.array[index];
            if (!target->king)
                target.health = 0;
            break;
    }
}

void Game::swap_attack_hp(Card* target)
{
    int tmp = target->health;
    target->health = target->attack;
    target->attack = tmp;
}

void Game::upgrade_piece(Card* target)
{
    switch (target->piece) {
        case p_knight:
            target->piece = p_bishop;
            break;

        case p_bishop:
            target->piece = p_rook;
            break;

        case p_rook:
            target->piece = p_queen;
            break;

        default:
            break;
    }
}

void Game::downgrade_piece(Card* target)
{
    switch (target->piece) {
        case p_queen:
            target->piece = p_rook;
            break;

        case p_rook:
            target->piece = p_bishop;
            break;

        case p_bishop:
            target->piece = p_knight;
            break;

        default:
            break;
    }
}

void Game::draw(int pid)
{
    if (tables[pid].n_draws > 0) {
        tables[pid].card_choices++;
        tables[pid].n_draws--;
    } else {
        tables[pid].fatique_dmg++;
        tables[pid].king.health -= tables[pid].fatique_dmg;
    }
}

void Game::copy_to_hand(Card* card, int pid)
{
}

void Game::summon(Card card)
{
    while (int y = 0; y < BOARD_SIZE; y++) {
        while (int x = 0; x < BOARD_SIZE; x++) {
            Location loc {y, x};
            if (!board[loc]) {
                spawn(card, loc, true);
                return;
            }
        }
    }
}

void Game::spawn(Card card, Location loc, bool summon)
{
    if (!summon)
        trigger(on_spawn, &card);

    board.set(loc, card);
}

void Game::damage(Card* attacker, Card* target, int n, bool spell, bool back, int collection)
{
    if (spell)
        n += tables[attacker->state.owner_id].spell_power;

    if (target->enchants.divine > 0) {
        target->enchants.divine = 0;
        return;
    }

    if (!spell && attacker->enchants.lifesteal > 0)
        if (tables[attacker->state.owner_id].king->health + n <= KING_HEALTH)
            tables[attacker->state.owner_id].king->health += n;

    if (target->enchants.astral > 0)
        tables[target->state.owner_id].king->health -= n;

    if (!spell && !target->king && attacker->enchants.poisonous > 0)
        target.health = 0;

    target->health -= n;

    if (target->king) {
        for (int i = 0; i < BOARD_SIZE * BOARD_SIZE; i++) {
            Card* card = board.array[i];

            if (!card->state.is_active)
                continue;

            if (card->state.owner_id == target->state.owner_id)
                trigger(on_friendly_king_damage, card);
            else
                trigger(on_enemy_king_damage, card);
        }
    }

    if (!spell && !back)
        trigger(on_damage_received, target);

    if (spell &&
        collection != 1 &&
        collection != 2 &&
        collection != 3 &&
        target->health <= 0)
    {
        target->health = 1;
    }
}

void Game::heal(Card* card, int n)
{
    card->health += n + tables[card->state.owner_id].spell_power;
}

void Game::gain_attack(Card* card, int n)
{
    card->attack += n + tables[card->state.owner_id].spell_power;
}

void Game::reduce_attack(Card* card, int n)
{
    card->attack -= n + tables[card->state.owner_id].spell_power;
    card->attack = min(0, card->attack);
}

void Game::gain_cost(Card* card, int n)
{
    card->cost += n + tables[card->state.owner_id].spell_power;
}

void Game::reduce_cost(Card* card, int n)
{
    card->cost -= n + tables[card->state.owner_id].spell_power;
    card->cost = min(0, card->cost);
}

void Game::gain_mana(int pid, int n)
{
    tables[pid].mana += n;
    tables[pid].mana = max(tables[pid].mana_max, tables[pid].mana);
}

void Game::reduce_mana(int oid, int n)
{
    tables[oid].mana -= n;
    tables[oid].mana = min(0, tables[oid].mana);
}

void Game::gain_spell_power(int pid, int n)
{
    tables[pid].spell_power += n;
}

void Game::reduce_spell_power(int oid, int n)
{
    tables[oid].spell_power -= n;
    tables[oid].spell_power = min(0, tables[oid].spell_power);
}

void Game::trigger_loop(int hook_id) // unused
{
    for (int i = 0; i < BOARD_SIZE * BOARD_SIZE; i++)
    {
        Card* card = board.array[i];

        if (!card->state.is_active)
            continue;

        trigger(hook_id, card);
    }
}

void Game::trigger(int hook_id, Card* caller)
{
    int i;

    if (caller->enchants.twinspell > 0)
        i = 2;
    else
        i = 1;

    for (int j = 0; j < i; j++)
        trigger_(hook_id, caller)
}

void Game::trigger_(int hook_id, Card* caller)
{
    if (card->body.hook != hook_id)
        return;

    if (card->enchants.silenced > 0)
        return;

    int length;
    bool is_enemy;

    Card* collection = get_collection(is_enemy, length, caller);

    for (int i = 0; i < length; i++) {

        Card* card = collection[i];

        if (card->king)
            continue;

        if (!get_target(caller, card, i, length))
            continue;

        if (card->enchants.elusive > 0 && is_enemy)
            continue;

        take_action(card, is_enemy);
    }
}

Card* Game::get_collection(bool &is_enemy, int &len, Card* card)
{
    int col = card->body.collection;
    int pid = card->state.owner_id;
    int oid = 1 - pid;

    switch col {
        case 0:
            is_enemy = false;
            return card;

        case 1:
            is_enemy = card->body.flip;
            return convert_map(board, len);

        case 2:
            is_enemy = false;
            return convert_map(board, pid, len);

        case 3:
            is_enemy = true;
            return convert_map(board, oid, len);

        case 4:
            is_enemy = false;
            return convert_arr(tables[pid].deck, len);

        case 5:
            is_enemy = false;
            return convert_arr(tables[pid].hand, len);

        case 6:
            is_enemy = true;
            return convert_arr(tables[oid].deck, len);

        case 7:
            is_enemy = true;
            return convert_arr(tables[oid].hand, len);

        case 8:
            is_enemy = false;
            return convert_arr(tables[pid].grave, len);

        case 9:
            is_enemy = true;
            return convert_arr(tables[oid].grave, len);

        default:
            error("switch error");
            return 0;
    }
}

int Game::get_param(Card* caller, Card* card)
{
    char pid = caller->state.owner_id;
    char oid = 1 - pid;

    switch caller->body.parameter {
        case 0:
            return 1;

        case 1:
            return 2;

        case 2:
            return 3;

        case 3:
            return 4;

        case 4:
            return 5;

        case 5:
            return 6;

        case 6:
            return 7;

        case 7:
            return 8;

        case 8:
            return 9;

        case 9:
            return 10;

        case 10:
            return caller->health;

        case 11:
            return caller->attack;

        case 12:
            return caller->cost;

        case 13:
            return card->health;

        case 14:
            return card->attack;

        case 15:
            return card->cost;

        case 16:
            return tables[pid].mana;

        case 17:
            return tables[oid].mana;

        case 18:
            return max(10, tables[pid].n_draws);

        case 19:
            return tables[pid].king.health / 5;

        case 20:
            return tables[oid].king.health / 5;

        case 21:
            return tables[pid].fatique_dmg;

        case 22:
            return tables[oid].fatique_dmg;

        case 23:
            return tables[pid].spell_power;

        case 24:
            return tables[oid].spell_power;

        default:
            error("switch error");
            return 0;
    }
}

bool Game::get_target(Card* caller, Card* card, int index, int length)
{
    char pid = card->state.owner_id;
    char oid = 1 - pid;

    if (caller->body.collection == 0)
        return true;

    switch card->body.selector {
        case 0:
            return true;

        case 1:
            if (collection == 1 || collection == 2 || collection == 3)
                return card->loc.y * BOARD_SIZE + card->loc.x % 2 == 0; // TODO FIX
            else
                return index % 2 == 0;

        case 2:
            if (collection == 1 || collection == 2 || collection == 3)
                return card->loc.y * BOARD_SIZE + card->loc.x % 2 == 1; // TODO FIX
            else
                return index % 2 == 1;

        case 3:
            return card->piece = p_queen;

        case 4:
            return card->piece = p_rook;

        case 5:
            return card->piece = p_bishop;

        case 6:
            return card->piece = p_knight;

        case 7:
            return card->health > get_param(caller, card);

        case 8:
            return card->health < get_param(caller, card);

        case 9:
            return card->attack > get_param(caller, card);

        case 10:
            return card->attack < get_param(caller, card);

        case 11:
            return card->cost > get_param(caller, card);

        case 12:
            return card->cost < get_param(caller, card);

        case 13:
            return card->health % 2 == 0;

        case 14:
            return card->health % 2 == 1;

        case 15:
            return card->attack % 2 == 0;

        case 16:
            return card->attack % 2 == 1;

        case 17:
            return card->cost % 2 == 0;

        case 18:
            return card->cost % 2 == 1;

        case 19:
            return tables[pid].deck_count[card->orig_id] == 0;

        case 20:
            return tables[pid].deck_count[card->orig_id] == 1;

        case 21:
            return card->enchants.divine
                || card->enchants.lifesteal
                || card->enchants.poisonous
                || card->enchants.stealth
                || card->enchants.elusive
                || card->enchants.reborn
                || card->enchants.immune
                || card->enchants.twinmove
                || card->enchants.twinfire
                || card->enchants.twinspell;

        case 22:
            return card->enchants.bleed
                || card->enchants.astral
                || card->enchants.chained
                || card->enchants.vulnerable
                || card->enchants.deficient
                || card->enchants.stunned
                || card->enchants.disarmed
                || card->enchants.weakened;
                || card->enchants.silenced;

        case 23:
            return card->enchants.divine
                || card->enchants.lifesteal
                || card->enchants.poisonous
                || card->enchants.stealth
                || card->enchants.elusive
                || card->enchants.reborn
                || card->enchants.immune
                || card->enchants.twinmove
                || card->enchants.twinfire
                || card->enchants.twinspell
                || card->enchants.bleed
                || card->enchants.astral
                || card->enchants.chained
                || card->enchants.vulnerable
                || card->enchants.deficient
                || card->enchants.stunned
                || card->enchants.disarmed
                || card->enchants.weakened;
                || card->enchants.silenced;

        case 24:
            if (collection == 1 || collection == 2 || collection == 3)
                return abs(card->loc.x - tables[pid].king->loc.x) == 1 ||
                       abs(card->loc.y - tables[pid].king->loc.y) == 1
            else
                return index < 3;

        case 25:
            if (collection == 1 || collection == 2 || collection == 3)
                return abs(card->loc.x - tables[oid].king->loc.x) == 1 ||
                       abs(card->loc.y - tables[oid].king->loc.y) == 1
            else
                return index > length - 3;

        default:
            error("switch error");
            return false;
    }
}

void Game::take_action(Card* card, bool is_enemy)
{
    int n = 1 + tables[pid].spell_power / 2;

    switch card->body.action {
        case 0:
            draw(pid);
            break;

        case 1:
            gain_mana(pid, 1);
            break;

        case 2:
            reduce_mana(oid, 1);
            break;

        case 3:
            gain_spell_power(pid, 1);
            break;

        case 4:
            reduce_spell_power(oid, 1);
            break;

        case 5:
            copy_to_hand(card, pid);
            break;

        case 6:
            summon(*card, pid);
            break;

        case 7:
            copy_to_hand(card, pid);
            // TODO remove from collection
            break;

        case 8:
            summon(*card, pid);
            // TODO remove from collection
            break;

        case 9:
            swap_attack_hp(card);
            break;

        case 10:
            if (is_enemy)
                damage(caller, card, 1, true, false);
            else
                heal(card, 1);
            break;

        case 11:
            if (is_enemy)
                reduce_attack(card, 1);
            else
                gain_attack(card, 1);
            break;

        case 12:
            if (is_enemy)
                gain_cost(card, 1);
            else
                reduce_cost(card, 1);
            break;

        case 13:
            if (is_enemy)
                downgrade_piece(card);
            else
                upgrade_piece(card);
            break;

        case 14:
            if (is_enemy)
                remove_enchants(card);
            else
                remove_curses(card);
            break;

        case 15:
            if (is_enemy)
                add_silenced(card, n);
            else
                add_twinspell(card, n);
            break;

        case 16:
            if (is_enemy)
                destroy(card);
            else
                add_poisonous(card, n);
            break;

        case 17:
            if (is_enemy)
                add_bleed(card, n);
            else
                add_divine(card, n);
            break;

        case 18:
            if (is_enemy)
                add_astral(card, n);
            else
                add_lifesteal(card, n);
            break;

        case 19:
            if (is_enemy)
                add_chained(card, n);
            else
                add_stealth(card, n);
            break;

        case 20:
            if (is_enemy)
                add_vulnerable(card, n);
            else
                add_elusive(card, n);
            break;

        case 21:
            if (is_enemy)
                add_deficient(card, n);
            else
                add_reborn(card, n);
            break;

        case 22:
            if (is_enemy)
                add_weakened(card, n);
            else
                add_immune(card, n);
            break;

        case 23:
            if (is_enemy)
                add_stunned(card, n);
            else
                add_twinmove(card, n);
            break;

        case 24:
            if (is_enemy)
                add_disarmed(card, n);
            else
                add_twinfire(card, n);
            break;

        default:
            error("switch error");
            break;
    }
}
