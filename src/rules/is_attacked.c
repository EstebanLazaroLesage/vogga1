#include "bitboard.h"
#include "directions.h"

int	is_attacked(t_bitboard *board, int square, int by_white)
{
	if ((g_knight_attacks[square] & board->pieces[by_white ? BN : WN]) != 0)
		return (1);
	if ((slide_attacks(board, square, g_lines)
				& (board->pieces[by_white ? BR : WR]
				| board->pieces[by_white ? BQ : WQ])) != 0)
		return (1);
	if ((slide_attacks(board, square, g_diagonals)
				& (board->pieces[by_white ? BB : WB]
				| board->pieces[by_white ? BQ : WQ])) != 0)
		return (1);
	if ((g_pawn_attacks[!by_white][square] & board->pieces[by_white ? BP : WP])
		!= 0)
		return (1);
	if ((g_king_attacks[square] & board->pieces[by_white ? BK : WK]) != 0)
		return (1);
	return (0);
}
