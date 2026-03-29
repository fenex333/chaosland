#ifndef CLIENT_H
#define CLIENT_H

#include "card.hpp"

struct Settings {
    int height;
    int width;
    float volume;
    bool display_rank;
};

void load_textures();
void draw_card(Card &card, int pos_x, int pos_y);
void draw_piece(char piece, Vector2 pos, bool friendly);
void gen_card_text(Body &body, char* text, int spell_power);

#endif
