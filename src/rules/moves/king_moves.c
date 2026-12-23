/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   king_moves.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elazaro <esteban.lazaro-lesage@learner.42  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/23 11:23:07 by elazaro           #+#    #+#             */
/*   Updated: 2026/12/23 11:25:28 by elazaro          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "bitboard.h"
#include "directions.h"

// 1 if valid castling, 0 else: right still held, rook in its corner, empty
// squares in between, king never on an attacked square
static int	is_castle(t_bitboard *board, t_move move, int to_play)
{
	t_castle	rights;
	t_bb		between;
	int			home;
	int			rook;

	home = to_play ? 60 : 4;
	rights = to_play ? board->black_castle : board->white_castle;
	if (move.start != home)
		return (0);
	if (move.end == home + 2 && rights.castle)
	{
		rook = home + 3;
		between = 1ULL << (home + 1) | 1ULL << (home + 2);
	}
	else if (move.end == home - 2 && rights.long_castle)
	{
		rook = home - 4;
		between = 1ULL << (home - 1) | 1ULL << (home - 2) | 1ULL << (home - 3);
	}
	else
		return (0);
	if ((1ULL << rook & board->pieces[to_play ? BR : WR]) == 0
		|| (between & board->pieces[BW]) != 0)
		return (0);
	return (!is_attacked(board, home, !to_play)
		&& !is_attacked(board, (home + move.end) / 2, !to_play)
		&& !is_attacked(board, move.end, !to_play));
}

int	king_moves(t_bitboard *board, t_move move)
{
	int	to_play;

	to_play = board->turn % 2;
	if ((1ULL << move.start & board->pieces[to_play ? BK : WK]) == 0)
		return (0);
	if ((1ULL << move.end & board->occupancy[to_play]) != 0)
		return (0);
	if ((1ULL << move.end & g_king_attacks[move.start]) != 0)
		return (1);
	return (is_castle(board, move, to_play));
}
