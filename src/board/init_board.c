/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_board.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elazaro <esteban.lazaro-lesage@learner.42  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/23 09:07:58 by elazaro           #+#    #+#             */
/*   Updated: 2026/12/23 12:22:03 by elazaro          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "bitboard.h"

// Allocate a board set to the starting position, or return NULL on failure
t_bitboard	*init_board(void)
{
	t_bitboard	*bitboard;

	bitboard = malloc(sizeof(t_bitboard));
	if (!bitboard)
		return (NULL);
	bitboard->pieces[WP] = 0x000000000000FF00ULL;
	bitboard->pieces[WN] = 0x0000000000000042ULL;
	bitboard->pieces[WB] = 0x0000000000000024ULL;
	bitboard->pieces[WR] = 0x0000000000000081ULL;
	bitboard->pieces[WQ] = 0x0000000000000008ULL;
	bitboard->pieces[WK] = 0x0000000000000010ULL;
	bitboard->pieces[BP] = 0x00FF000000000000ULL;
	bitboard->pieces[BN] = 0x4200000000000000ULL;
	bitboard->pieces[BB] = 0x2400000000000000ULL;
	bitboard->pieces[BR] = 0x8100000000000000ULL;
	bitboard->pieces[BQ] = 0x0800000000000000ULL;
	bitboard->pieces[BK] = 0x1000000000000000ULL;
	bitboard->pieces[BW] = 0xFFFF00000000FFFFULL;
	bitboard->occupancy[WHITE] = 0x000000000000FFFFULL;
	bitboard->occupancy[BLACK] = 0xFFFF000000000000ULL;
	bitboard->turn = 0;
	bitboard->en_passant = -1;
	bitboard->white_castle.long_castle = 1;
	bitboard->white_castle.castle = 1;
	bitboard->black_castle.long_castle = 1;
	bitboard->black_castle.castle = 1;
	return (bitboard);
}
