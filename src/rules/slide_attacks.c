#include "bitboard.h"

t_bb	slide_attacks(t_bitboard *board, int square, const int dir[][2])
{
	t_bb	out;
	int		col;
	int		row;

	out = 0;
	for (int i = 0; i < 4; i++)
	{
		col = square % 8 + dir[i][0];
		row = square / 8 + dir[i][1];
		while (col >= 0 && col <= 7 && row >= 0 && row <= 7)
		{
			out |= 1ULL << (row * 8 + col);
			if ((1ULL << (row * 8 + col) & board->pieces[BW]) != 0)
				break ;
			col += dir[i][0];
			row += dir[i][1];
		}
	}
	return (out);
}
