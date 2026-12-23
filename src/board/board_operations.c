/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   board_operations.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elazaro <esteban.lazaro-lesage@learner.42  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/23 08:57:11 by elazaro           #+#    #+#             */
/*   Updated: 2026/12/23 10:16:59 by elazaro          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "bitboard.h"

// Turn on the bit of the given square
void	set_cell_state(t_bb *piece, int index)
{
	t_bb	new_bit;

	new_bit = 1ULL << index;
	*piece |= new_bit;
}

// Return the index of the piece on the index's start square, or -1 if empty
int	get_piece(t_bitboard *board, int index)
{
	t_bb	pos;

	pos = 0;
	set_cell_state(&pos, index);
	for (int i = 0; i < NB_BB - 1; i++)
	{
		if ((pos & board->pieces[i]) != 0)
			return (i);
	}
	return (-1);
}

// Apply a move to the board
void	play_move(t_bitboard *board, t_move move)
{
	int		start_piece;
	int		captured_piece;
	t_bb	mask;

	start_piece = get_piece(board, move.start);
	if (start_piece < 0)
		return ;
	mask = 1ULL << move.start | 1ULL << move.end;
	if ((1ULL << move.end & board->pieces[BW]) != 0)
	{
		captured_piece = get_piece(board, move.end);
		board->pieces[BW] ^= 1ULL << move.start;
		board->pieces[start_piece] ^= mask;
		board->pieces[captured_piece] ^= 1ULL << move.end;
	}
	else
	{
		board->pieces[BW] ^= mask;
		board->pieces[start_piece] ^= mask;
	}
}
