/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pawn_moves.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elazaro <esteban.lazaro-lesage@learner.42  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/23 10:23:50 by elazaro           #+#    #+#             */
/*   Updated: 2026/12/23 11:22:57 by elazaro          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "bitboard.h"
#include "directions.h"

// 1 if valid single or double push, 0 else
static int	is_valid_push(t_bitboard *board, t_move move)
{
	int	dir;
	int	start_row;

	dir = board->turn % 2 ? -1 : 1;
	start_row = board->turn % 2 ? 6 : 1;
	if ((1ULL << move.end & board->pieces[BW]) != 0)
		return (0);
	if (move.start + 8 * dir == move.end)
		return (1);
	if (move.start + 16 * dir == move.end && move.start / 8 == start_row
		&& (1ULL << (move.start + 8 * dir) & board->pieces[BW]) == 0)
		return (1);
	return (0);
}

// 1 if valid pawn move, 0 else
int	pawn_moves(t_bitboard *board, t_move move)
{
	int	to_play;

	to_play = board->turn % 2;
	if ((1ULL << move.start & board->pieces[to_play ? BP : WP]) == 0)
		return (0);
	if ((1ULL << move.end & g_pawn_attacks[to_play][move.start]) != 0
		&& ((1ULL << move.end & board->occupancy[!to_play]) != 0
			|| move.end == board->en_passant))
		return (1);
	return (is_valid_push(board, move));
}

// Mask of the end squares the pawn on this square can reach, own king ignored,
// 0 if there is no pawn of the side to play there
t_bb	pawn_mask(t_bitboard *board, int square)
{
	int		to_play;
	int		dir;
	t_bb	targets;
	t_bb	moves;

	to_play = board->turn % 2;
	if ((1ULL << square & board->pieces[to_play ? BP : WP]) == 0)
		return (0);
	dir = to_play ? -8 : 8;
	targets = board->occupancy[!to_play];
	if (board->en_passant >= 0)
		targets |= 1ULL << board->en_passant;
	moves = g_pawn_attacks[to_play][square] & targets;
	if ((1ULL << (square + dir) & board->pieces[BW]) == 0)
	{
		moves |= 1ULL << (square + dir);
		if (square / 8 == (to_play ? 6 : 1))
			moves |= 1ULL << (square + 2 * dir) & ~board->pieces[BW];
	}
	return (moves);
}
