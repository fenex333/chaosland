#include <stdio.h>
#include <stdlib.h>
#include "raylib.h"
#include "assets.hpp"
#include "client.hpp"
#include "card.hpp"

extern Assets assets;
extern Settings settings;

void draw_card(Card &card, int pos_x, int pos_y)
{
    bool is_enemy;
    int x = pos_x + 55;
    int y = pos_y + 15;
    int offset = 70;
    Vector2 pos = {x, y};
    Vector2 pos_card = {pos_x, pos_y};
    float card_scale = 0.3;

    DrawTextureEx(assets.card_back, pos_card, 0.0, card_scale, WHITE);

    switch (card.body.hook) {
        case 0:
            DrawTexture(assets.on_spawn, x, y, WHITE);
            break;

        case 1:
            DrawTexture(assets.on_death, x, y, WHITE);
            break;

        case 2:
            DrawTexture(assets.on_turn_begin, x, y, WHITE);
            break;

        case 3:
            DrawTexture(assets.on_turn_end, x, y, WHITE);
            break;

        case 4:
            DrawTexture(assets.on_attack, x, y, WHITE);
            break;

        case 5:
            DrawTexture(assets.on_move, x, y, WHITE);
            break;

        case 6:
            DrawTexture(assets.on_damage_received, x, y, WHITE);
            break;

        case 7:
            DrawTexture(assets.king_white, x, y, WHITE);
            break;

        case 8:
            DrawTexture(assets.king_black, x, y, WHITE);
            break;

        case 9:
            DrawTexture(assets.on_enchant_acquire, x, y, WHITE);
            break;

        default:
            printf("error: out of range");
            exit(1);
    }

    y += offset;

    switch (card.body.collection) {
        case 0:
            is_enemy = false;
            DrawTexture(assets.this_card, x, y, WHITE);
            break;

        case 1:
            is_enemy = card.body.flip;
            DrawTexture(assets.board, x, y, WHITE);
            break;

        case 2:
            is_enemy = false;
            DrawTexture(assets.board, x, y, WHITE);
            DrawTexture(assets.friendly, x, y, WHITE);
            break;

        case 3:
            is_enemy = true;
            DrawTexture(assets.board, x, y, WHITE);
            DrawTexture(assets.enemy, x, y, WHITE);
            break;

        case 4:
            is_enemy = false;
            DrawTexture(assets.deck, x, y, WHITE);
            DrawTexture(assets.friendly, x, y, WHITE);
            break;

        case 5:
            is_enemy = false;
            DrawTexture(assets.hand, x, y, WHITE);
            DrawTexture(assets.friendly, x, y, WHITE);
            break;

        case 6:
            is_enemy = true;
            DrawTexture(assets.deck, x, y, WHITE);
            DrawTexture(assets.enemy, x, y, WHITE);
            break;

        case 7:
            is_enemy = true;
            DrawTexture(assets.hand, x, y, WHITE);
            DrawTexture(assets.enemy, x, y, WHITE);
            break;

        case 8:
            is_enemy = false;
            DrawTexture(assets.graveyard, x, y, WHITE);
            DrawTexture(assets.friendly, x, y, WHITE);
            break;

        case 9:
            is_enemy = true;
            DrawTexture(assets.graveyard, x, y, WHITE);
            DrawTexture(assets.enemy, x, y, WHITE);
            break;

        default:
            printf("error: out of range");
            exit(1);
    }

    y += offset;

    switch (card.body.action) {
        case 0:
            DrawTexture(assets.draw_card, x, y, WHITE);
            break;

        case 1:
            DrawTexture(assets.alter_mana, x, y, WHITE);
            DrawTexture(assets.gain, x, y, WHITE);
            break;

        case 2:
            DrawTexture(assets.alter_mana, x, y, WHITE);
            DrawTexture(assets.reduce, x, y, WHITE);
            break;

        case 3:
            DrawTexture(assets.alter_spell_power, x, y, WHITE);
            DrawTexture(assets.gain, x, y, WHITE);
            break;

        case 4:
            DrawTexture(assets.alter_spell_power, x, y, WHITE);
            DrawTexture(assets.reduce, x, y, WHITE);
            break;

        case 5:
            DrawTexture(assets.hand, x, y, WHITE);
            DrawTexture(assets.copy_to, x, y, WHITE);
            break;

        case 6:
            DrawTexture(assets.board, x, y, WHITE);
            DrawTexture(assets.copy_to, x, y, WHITE);
            break;

        case 7:
            DrawTexture(assets.hand, x, y, WHITE);
            DrawTexture(assets.move_to, x, y, WHITE);
            break;

        case 8:
            DrawTexture(assets.board, x, y, WHITE);
            DrawTexture(assets.move_to, x, y, WHITE);
            break;

        case 9:
            DrawTexture(assets.swap, x, y, WHITE);
            break;

        case 10:
            DrawTexture(assets.alter_health, x, y, WHITE);
            if (is_enemy)
                DrawTexture(assets.reduce, x, y, WHITE);
            else
                DrawTexture(assets.gain, x, y, WHITE);
            break;

        case 11:
            DrawTexture(assets.alter_attack, x, y, WHITE);
            if (is_enemy)
                DrawTexture(assets.reduce, x, y, WHITE);
            else
                DrawTexture(assets.gain, x, y, WHITE);
            break;

        case 12:
            DrawTexture(assets.alter_cost, x, y, WHITE);
            if (is_enemy)
                DrawTexture(assets.gain, x, y, WHITE);
            else
                DrawTexture(assets.reduce, x, y, WHITE);
            break;

        case 13:
            DrawTexture(assets.rook_black, x, y, WHITE);
            if (is_enemy)
                DrawTexture(assets.reduce, x, y, WHITE);
            else
                DrawTexture(assets.gain, x, y, WHITE);
            break;

        case 14:
            if (is_enemy)
                DrawTexture(assets.remove_enchants, x, y, WHITE);
            else
                DrawTexture(assets.remove_curses, x, y, WHITE);
            break;

        case 15:
            if (is_enemy)
                DrawTexture(assets.silenced, x, y, WHITE);
            else
                DrawTexture(assets.twinspell, x, y, WHITE);
            break;

        case 16:
            if (is_enemy)
                DrawTexture(assets.destroy, x, y, WHITE);
            else
                DrawTexture(assets.poisonous, x, y, WHITE);
            break;

        case 17:
            if (is_enemy)
                DrawTexture(assets.bleed, x, y, WHITE);
            else
                DrawTexture(assets.divine, x, y, WHITE);
            break;

        case 18:
            if (is_enemy)
                DrawTexture(assets.astral, x, y, WHITE);
            else
                DrawTexture(assets.lifesteal, x, y, WHITE);
            break;

        case 19:
            if (is_enemy)
                DrawTexture(assets.chained, x, y, WHITE);
            else
                DrawTexture(assets.stealth, x, y, WHITE);
            break;

        case 20:
            if (is_enemy)
                DrawTexture(assets.vulnerable, x, y, WHITE);
            else
                DrawTexture(assets.elusive, x, y, WHITE);
            break;

        case 21:
            if (is_enemy)
                DrawTexture(assets.deficient, x, y, WHITE);
            else
                DrawTexture(assets.reborn, x, y, WHITE);
            break;

        case 22:
            if (is_enemy)
                DrawTexture(assets.weakened, x, y, WHITE);
            else
                DrawTexture(assets.immune, x, y, WHITE);
            break;

        case 23:
            if (is_enemy)
                DrawTexture(assets.stunned, x, y, WHITE);
            else
                DrawTexture(assets.twinmove, x, y, WHITE);
            break;

        case 24:
            if (is_enemy)
                DrawTexture(assets.disarmed, x, y, WHITE);
            else
                DrawTexture(assets.twinfire, x, y, WHITE);
            break;

        default:
            printf("error: out of range");
            exit(1);
    }

    int font_size = 40;

    char cost   [4];
    char attack [4];
    char health [4];

    sprintf(cost,   "%i", card.cost);
    sprintf(attack, "%i", card.attack);
    sprintf(health, "%i", card.health);

    Vector2 cost_pos   = {pos_x-10,  pos_y-10};
    Vector2 attack_pos = {pos_x-10,  pos_y+220};
    Vector2 health_pos = {pos_x+160, pos_y+220};
    Vector2 piece_pos  = {pos_x+145, pos_y-20};

    DrawTextEx(assets.font, cost,   cost_pos,   font_size, 0.0, BLUE);
    DrawTextEx(assets.font, attack, attack_pos, font_size, 0.0, RED);
    DrawTextEx(assets.font, health, health_pos, font_size, 0.0, GREEN);

    draw_piece(card.piece, piece_pos, false);
}
