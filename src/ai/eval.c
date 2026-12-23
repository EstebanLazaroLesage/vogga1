#include "ai.h"
#include "bitboard.h"

static int	count_piece(int piece, int square)
{
	switch (piece)
	{
	case WP:
		return (g_pawn_table[square ^ 56]);
	case WN:
		return (g_knight_table[square ^ 56]);
	case WB:
		return (g_bishop_table[square ^ 56]);
	case WR:
		return (g_rook_table[square ^ 56]);
	case WQ:
		return (g_queen_table[square ^ 56]);
	case WK:
		return (g_king_middle_table[square ^ 56]);
	case BP:
		return (-g_pawn_table[square]);
	case BN:
		return (-g_knight_table[square]);
	case BB:
		return (-g_bishop_table[square]);
	case BR:
		return (-g_rook_table[square]);
	case BQ:
		return (-g_queen_table[square]);
	case BK:
		return (-g_king_middle_table[square]);
	default:
		return (0);
	}
}

int	eval(t_bitboard *board)
{
	int			output;
	t_bitboard	copy_board;

	copy_board = *board;
	output = 0;
	for (int i = 0; i < NB_BB - 1; i++)
	{
		output += __builtin_popcountll(copy_board.pieces[i]) * g_values[i];
		while (copy_board.pieces[i] != 0)
		{
			output += count_piece(i, __builtin_ctzll(copy_board.pieces[i]));
			copy_board.pieces[i] &= (copy_board.pieces[i] - 1);
		}
	}
	return (output);
}
