#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "card.hpp"

void gen_card_text(Body &body, char* text, int spell_power)
{
    bool is_enemy;
    char hook_str       [100];
    char action_str     [100];
    char selector_str   [100];
    char parameter_str  [100];
    char collection_str [100];

    switch (body.hook) {
        case 0:
            strcpy(hook_str, "this spawns");
            break;

        case 1:
            strcpy(hook_str, "this dies");
            break;

        case 2:
            strcpy(hook_str, "turn begins");
            break;

        case 3:
            strcpy(hook_str, "turn ends");
            break;

        case 4:
            strcpy(hook_str, "this attacks");
            break;

        case 5:
            strcpy(hook_str, "this moves");
            break;

        case 6:
            strcpy(hook_str, "this gets damage");
            break;

        case 7:
            strcpy(hook_str, "friendly king gets damage");
            break;

        case 8:
            strcpy(hook_str, "enemy king gets damage");
            break;

        case 9:
            strcpy(hook_str, "this gets enchanted");
            break;

        default:
            printf("error: out of range");
            exit(1);
    }

    switch (body.collection) {
        case 0:
            is_enemy = false;
            strcpy(collection_str, "this card");
            break;

        case 1:
            is_enemy = body.flip;
            strcpy(collection_str, "every card on board");
            break;

        case 2:
            is_enemy = false;
            strcpy(collection_str, "every friendly card on board");
            break;

        case 3:
            is_enemy = true;
            strcpy(collection_str, "every opponent card on board");
            break;

        case 4:
            is_enemy = false;
            strcpy(collection_str, "every card in your deck");
            break;

        case 5:
            is_enemy = false;
            strcpy(collection_str, "every card in your hand");
            break;

        case 6:
            is_enemy = true;
            strcpy(collection_str, "every card in opponent deck");
            break;

        case 7:
            is_enemy = true;
            strcpy(collection_str, "every card in opponent hand");
            break;

        case 8:
            is_enemy = false;
            strcpy(collection_str, "every card in your graveyard");
            break;

        case 9:
            is_enemy = true;
            strcpy(collection_str, "every card in opponent graveyard");
            break;

        default:
            printf("error: out of range");
            exit(1);
    }

    switch (body.parameter) {
        case 0:
            strcpy(parameter_str, "1");
            break;

        case 1:
            strcpy(parameter_str, "2");
            break;

        case 2:
            strcpy(parameter_str, "3");
            break;

        case 3:
            strcpy(parameter_str, "4");
            break;

        case 4:
            strcpy(parameter_str, "5");
            break;

        case 5:
            strcpy(parameter_str, "6");
            break;

        case 6:
            strcpy(parameter_str, "7");
            break;

        case 7:
            strcpy(parameter_str, "8");
            break;

        case 8:
            strcpy(parameter_str, "9");
            break;

        case 9:
            strcpy(parameter_str, "10");
            break;

        case 10:
            strcpy(parameter_str, "health of this");
            break;

        case 11:
            strcpy(parameter_str, "attack of this");
            break;

        case 12:
            strcpy(parameter_str, "cost of this");
            break;

        case 13:
            strcpy(parameter_str, "health of the card");
            break;

        case 14:
            strcpy(parameter_str, "attack of the card");
            break;

        case 15:
            strcpy(parameter_str, "cost of the card");
            break;

        case 16:
            strcpy(parameter_str, "your current mana");
            break;

        case 17:
            strcpy(parameter_str, "opponent's current mana");
            break;

        case 18:
            strcpy(parameter_str, "current number of turns (max 10)");
            break;

        case 19:
            strcpy(parameter_str, "friendly king health");
            break;

        case 20:
            strcpy(parameter_str, "opponent king health");
            break;

        case 21:
            strcpy(parameter_str, "your fatique damage");
            break;

        case 22:
            strcpy(parameter_str, "opponent fatique damage");
            break;

        case 23:
            strcpy(parameter_str, "your spell power");
            break;

        case 24:
            strcpy(parameter_str, "opponent spell power");
            break;

        default:
            printf("error: out of range");
            exit(1);
    }

    switch (body.selector) {
        case 0:
            break;

        case 1:
            if (body.collection == 1 || body.collection == 2 || body.collection == 3)
                strcpy(selector_str, "is on white square");
            else
                strcpy(selector_str, "has even index");
            break;

        case 2:
            if (body.collection == 1 || body.collection == 2 || body.collection == 3)
                strcpy(selector_str, "is on black square");
            else
                strcpy(selector_str, "has odd index");
            break;

        case 3:
            strcpy(selector_str, "piece is queen");
            break;

        case 4:
            strcpy(selector_str, "piece is rook");
            break;

        case 5:
            strcpy(selector_str, "piece is bishop");
            break;

        case 6:
            strcpy(selector_str, "piece is knight");
            break;

        case 7:
            sprintf(selector_str, "health > %s", parameter_str);
            break;

        case 8:
            sprintf(selector_str, "health < %s", parameter_str);
            break;

        case 9:
            sprintf(selector_str, "attack > %s", parameter_str);
            break;

        case 10:
            sprintf(selector_str, "attack < %s", parameter_str);
            break;

        case 11:
            sprintf(selector_str, "cost > %s", parameter_str);
            break;

        case 12:
            sprintf(selector_str, "cost < %s", parameter_str);
            break;

        case 13:
            strcpy(selector_str, "health is even");
            break;

        case 14:
            strcpy(selector_str, "health is odd");
            break;

        case 15:
            strcpy(selector_str, "attack is even");
            break;

        case 16:
            strcpy(selector_str, "attack is odd");
            break;

        case 17:
            strcpy(selector_str, "cost is even");
            break;

        case 18:
            strcpy(selector_str, "cost is odd");
            break;

        case 19:
            strcpy(selector_str, "has duplicates");
            break;

        case 20:
            strcpy(selector_str, "has no duplicates");
            break;

        case 21:
            strcpy(selector_str, "has enchants");
            break;

        case 22:
            strcpy(selector_str, "has curses");
            break;

        case 23:
            strcpy(selector_str, "has enchants or curses");
            break;

        case 24:
            if (body.collection == 1 || body.collection == 2 || body.collection == 3)
                strcpy(selector_str, "is near your king");
            else
                strcpy(selector_str, "is one of first 3 card");
            break;

        case 25:
            if (body.collection == 1 || body.collection == 2 || body.collection == 3)
                strcpy(selector_str, "is near opponents king");
            else
                strcpy(selector_str, "is one of last 3 card");
            break;

        default:
            printf("error: out of range");
            exit(1);
    }

    switch (body.action) {
        case 0:
            strcpy(action_str, "draw a card");
            break;

        case 1:
            strcpy(action_str, "gain +1 mana");
            break;

        case 2:
            strcpy(action_str, "reduce -1 mana for opponent");
            break;

        case 3:
            strcpy(action_str, "gain +1 spell power");
            break;

        case 4:
            strcpy(action_str, "reduce -1 spell power for opponent");
            break;

        case 5:
            strcpy(action_str, "add copy to your hand");
            break;

        case 6:
            strcpy(action_str, "add copy to the board");
            break;

        case 7:
            strcpy(action_str, "move to your hand");
            break;

        case 8:
            strcpy(action_str, "move to the board");
            break;

        case 9:
            strcpy(action_str, "swap attack & health");
            break;

        case 10:
            if (is_enemy)
                sprintf(action_str, "deal -%i damage", spell_power + 1);
            else
                sprintf(action_str, "heal by +%i hp", spell_power + 1);
            break;

        case 11:
            if (is_enemy)
                sprintf(action_str, "decrease attack by -%i", spell_power + 1);
            else
                sprintf(action_str, "increase attack by +%i", spell_power + 1);
            break;

        case 12:
            if (is_enemy)
                sprintf(action_str, "increase cost by +%i", spell_power + 1);
            else
                sprintf(action_str, "decrease cost by -%i", spell_power + 1);
            break;

        case 13:
            if (is_enemy)
                strcpy(action_str, "downgrade chess piece");
            else
                strcpy(action_str, "upgrade chess piece");
            break;

        case 14:
            if (is_enemy)
                strcpy(action_str, "remove all enchantments");
            else
                strcpy(action_str, "remove all curses");
            break;

        case 15:
            if (is_enemy)
                strcpy(action_str, "add silenced for +1 turn");
            else
                strcpy(action_str, "add twinspell for +1 turn");
            break;

        case 16:
            if (is_enemy)
                strcpy(action_str, "destroy the card");
            else
                strcpy(action_str, "add poisonous for +1 turn");
            break;

        case 17:
            if (is_enemy)
                strcpy(action_str, "add bleed for +1 turn");
            else
                strcpy(action_str, "add divine for +1 turn");
            break;

        case 18:
            if (is_enemy)
                strcpy(action_str, "add astral for +1 turn");
            else
                strcpy(action_str, "add lifesteal for +1 turn");
            break;

        case 19:
            if (is_enemy)
                strcpy(action_str, "add chained for +1 turn");
            else
                strcpy(action_str, "add stealth for +1 turn");
            break;

        case 20:
            if (is_enemy)
                strcpy(action_str, "add vulnerable for +1 turn");
            else
                strcpy(action_str, "add elusive for +1 turn");
            break;

        case 21:
            if (is_enemy)
                strcpy(action_str, "add deficient for +1 turn");
            else
                strcpy(action_str, "add reborn for +1 turn");
            break;

        case 22:
            if (is_enemy)
                strcpy(action_str, "add weakened for +1 turn");
            else
                strcpy(action_str, "add immune for +1 turn");
            break;

        case 23:
            if (is_enemy)
                strcpy(action_str, "add stunned for +1 turn");
            else
                strcpy(action_str, "add twinmove for +1 turn");
            break;

        case 24:
            if (is_enemy)
                strcpy(action_str, "add disarmed for +1 turn");
            else
                strcpy(action_str, "add twinfire for +1 turn");
            break;

        default:
            printf("error: out of range");
            exit(1);
    }


    if (body.collection == 0)
        sprintf(text, "when %s\n%s\n\n\n\n", hook_str, action_str);
    else
        if (body.selector == 0)
            sprintf(text, "when %s\nfor %s\n%s\n%s\n\n\n", hook_str, collection_str, action_str, parameter_str);
        else
            sprintf(text, "when %s\nfor %s\nif card %s\n%s\n%s\n\n\n", hook_str, collection_str, selector_str, action_str, parameter_str);
}
