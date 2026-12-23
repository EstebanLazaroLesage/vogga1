/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   board_operations.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elazaro <esteban.lazaro-lesage@learner.42  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/23 08:57:11 by elazaro           #+#    #+#             */
/*   Updated: 2026/12/23 11:40:04 by elazaro          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "bitboard.h"

// Return the index of the piece on the index's start square, or -1 if empty
int	get_piece(t_bitboard *board, int index)
{
	for (int i = 0; i < NB_BB - 1; i++)
	{
		if ((1ULL << index & board->pieces[i]) != 0)
			return (i);
	}
	return (-1);
}

// Remove the pawn captured en passant: it is behind the end square
static void	capture_en_passant(t_bitboard *board, t_move move, int to_play)
{
	t_bb	captured;

	captured = 1ULL << (to_play ? move.end + 8 : move.end - 8);
	board->pieces[to_play ? WP : BP] ^= captured;
	board->pieces[BW] ^= captured;
	board->occupancy[!to_play] ^= captured;
}

// Move the castling rook to the other side of the king
static void	move_castle_rook(t_bitboard *board, t_move move, int to_play)
{
	t_bb	mask;

	if (move.end > move.start)
		mask = 1ULL << (move.start + 3) | 1ULL << (move.start + 1);
	else
		mask = 1ULL << (move.start - 4) | 1ULL << (move.start - 1);
	board->pieces[to_play ? BR : WR] ^= mask;
	board->pieces[BW] ^= mask;
	board->occupancy[to_play] ^= mask;
}

// A move from or to a corner or king square loses the matching rights
static void	update_castle_rights(t_bitboard *board, t_bb mask)
{
	if (mask & (1ULL << 4 | 1ULL << 0))
		board->white_castle.long_castle = 0;
	if (mask & (1ULL << 4 | 1ULL << 7))
		board->white_castle.castle = 0;
	if (mask & (1ULL << 60 | 1ULL << 56))
		board->black_castle.long_castle = 0;
	if (mask & (1ULL << 60 | 1ULL << 63))
		board->black_castle.castle = 0;
}

// Apply a move to the board; always promotes to a queen
void	play_move(t_bitboard *board, t_move move)
{
	int		start_piece;
	int		captured_piece;
	t_bb	mask;
	int		to_play;

	start_piece = get_piece(board, move.start);
	if (start_piece < 0)
		return ;
	mask = 1ULL << move.start | 1ULL << move.end;
	to_play = board->turn % 2;
	if ((1ULL << move.end & board->pieces[BW]) != 0)
	{
		captured_piece = get_piece(board, move.end);
		board->pieces[BW] ^= 1ULL << move.start;
		board->pieces[start_piece] ^= mask;
		board->pieces[captured_piece] ^= 1ULL << move.end;
		board->occupancy[!to_play] ^= 1ULL << move.end;
	}
	else
	{
		if (start_piece % 6 == WP && move.end == board->en_passant)
			capture_en_passant(board, move, to_play);
		board->pieces[BW] ^= mask;
		board->pieces[start_piece] ^= mask;
	}
	board->occupancy[to_play] ^= mask;
	if (start_piece % 6 == WK && abs(move.end - move.start) == 2)
		move_castle_rook(board, move, to_play);
	if (start_piece % 6 == WP && (move.end / 8 == 7 || move.end / 8 == 0))
	{
		board->pieces[start_piece] ^= 1ULL << move.end;
		board->pieces[to_play ? BQ : WQ] ^= 1ULL << move.end;
	}
	update_castle_rights(board, mask);
	board->en_passant = -1;
	if (start_piece % 6 == WP && abs(move.end - move.start) == 16)
		board->en_passant = (move.start + move.end) / 2;
	board->turn++;
}
