#include "assets.hpp"

#define LOAD_TEXTURE(X) \
    image = LoadImageFromMemory(".png", X ## _png, X ## _png_len); \
    assets.X = LoadTextureFromImage(image); \
    UnloadImage(image);

Assets assets;

void load_textures()
{
    #include "alter_attack.h"
    #include "alter_cost.h"
    #include "alter_health.h"
    #include "alter_mana.h"
    #include "alter_spell_power.h"
    #include "astral.h"
    #include "bishop_black.h"
    #include "bishop_white.h"
    #include "bleed.h"
    #include "board.h"
    #include "chained.h"
    #include "copy_to.h"
    #include "deck.h"
    #include "deficient.h"
    #include "destroy.h"
    #include "disarmed.h"
    #include "divine.h"
    #include "draw_card.h"
    #include "elusive.h"
    #include "enemy.h"
    #include "fatique.h"
    #include "font.h"
    #include "friendly.h"
    #include "gain.h"
    #include "graveyard.h"
    #include "hand.h"
    #include "immune.h"
    #include "king_black.h"
    #include "king_white.h"
    #include "knight_black.h"
    #include "knight_white.h"
    #include "lifesteal.h"
    #include "move_to.h"
    #include "on_attack.h"
    #include "on_damage_received.h"
    #include "on_death.h"
    #include "on_enchant_acquire.h"
    #include "on_game_start.h"
    #include "on_move.h"
    #include "on_spawn.h"
    #include "on_turn_begin.h"
    #include "on_turn_end.h"
    #include "poisonous.h"
    #include "queen_black.h"
    #include "queen_white.h"
    #include "reborn.h"
    #include "reduce.h"
    #include "remove_curses.h"
    #include "remove_enchants.h"
    #include "rook_black.h"
    #include "rook_white.h"
    #include "pawn_black.h"
    #include "pawn_white.h"
    #include "silenced.h"
    #include "stealth.h"
    #include "stunned.h"
    #include "swap.h"
    #include "this_card.h"
    #include "twinfire.h"
    #include "twinmove.h"
    #include "twinspell.h"
    #include "vulnerable.h"
    #include "weakened.h"
    #include "card_back.h"

    Image image;

    LOAD_TEXTURE(alter_attack)
    LOAD_TEXTURE(alter_cost)
    LOAD_TEXTURE(alter_health)
    LOAD_TEXTURE(alter_mana)
    LOAD_TEXTURE(alter_spell_power)
    LOAD_TEXTURE(astral)
    LOAD_TEXTURE(bishop_black)
    LOAD_TEXTURE(bishop_white)
    LOAD_TEXTURE(bleed)
    LOAD_TEXTURE(board)
    LOAD_TEXTURE(chained)
    LOAD_TEXTURE(copy_to)          // decrease size
    LOAD_TEXTURE(deck)
    LOAD_TEXTURE(deficient)
    LOAD_TEXTURE(destroy)
    LOAD_TEXTURE(disarmed)
    LOAD_TEXTURE(divine)
    LOAD_TEXTURE(draw_card)
    LOAD_TEXTURE(elusive)
    LOAD_TEXTURE(enemy)            // decrease size
    LOAD_TEXTURE(fatique)
    LOAD_TEXTURE(friendly)         // decrease size
    LOAD_TEXTURE(gain)             // decrease size
    LOAD_TEXTURE(graveyard)
    LOAD_TEXTURE(hand)
    LOAD_TEXTURE(immune)
    LOAD_TEXTURE(king_black)
    LOAD_TEXTURE(king_white)
    LOAD_TEXTURE(knight_black)
    LOAD_TEXTURE(knight_white)
    LOAD_TEXTURE(lifesteal)
    LOAD_TEXTURE(move_to)          // decrease size
    LOAD_TEXTURE(on_attack)
    LOAD_TEXTURE(on_damage_received)
    LOAD_TEXTURE(on_death)
    LOAD_TEXTURE(on_enchant_acquire)
    LOAD_TEXTURE(on_game_start)
    LOAD_TEXTURE(on_move)
    LOAD_TEXTURE(on_spawn)
    LOAD_TEXTURE(on_turn_begin)
    LOAD_TEXTURE(on_turn_end)
    LOAD_TEXTURE(poisonous)
    LOAD_TEXTURE(queen_black)
    LOAD_TEXTURE(queen_white)
    LOAD_TEXTURE(reborn)
    LOAD_TEXTURE(reduce)           // decrease size
    LOAD_TEXTURE(remove_curses)
    LOAD_TEXTURE(remove_enchants)
    LOAD_TEXTURE(rook_black)
    LOAD_TEXTURE(rook_white)
    LOAD_TEXTURE(pawn_black)
    LOAD_TEXTURE(pawn_white)
    LOAD_TEXTURE(silenced)
    LOAD_TEXTURE(stealth)
    LOAD_TEXTURE(stunned)
    LOAD_TEXTURE(swap)
    LOAD_TEXTURE(this_card)
    LOAD_TEXTURE(twinfire)
    LOAD_TEXTURE(twinmove)
    LOAD_TEXTURE(twinspell)
    LOAD_TEXTURE(vulnerable)
    LOAD_TEXTURE(weakened)
    LOAD_TEXTURE(card_back)

    assets.font = LoadFontFromMemory(".otf", font, font_len, 48, 0, 400);
}
