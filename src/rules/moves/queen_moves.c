#include "bitboard.h"
#include "directions.h"

int	queen_moves(t_bitboard *board, t_move move)
{
	int	to_play;

	to_play = board->turn % 2;
	if ((1ULL << move.start & board->pieces[to_play ? BQ : WQ]) == 0)
		return (0);
	if ((1ULL << move.end & board->occupancy[to_play]) != 0)
		return (0);
	if ((1ULL << move.end & slide_attacks(board, move.start, g_diagonals)) != 0)
		return (1);
	if ((1ULL << move.end & slide_attacks(board, move.start, g_lines)) != 0)
		return (1);
	return (0);
}
