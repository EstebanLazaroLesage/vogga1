/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   knight_moves.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elazaro <esteban.lazaro-lesage@learner.42  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/23 10:57:13 by elazaro           #+#    #+#             */
/*   Updated: 2026/12/23 11:22:52 by elazaro          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "bitboard.h"
#include "directions.h"

int	knight_moves(t_bitboard *board, t_move move)
{
	int	to_play;

	to_play = board->turn % 2;
	if ((1ULL << move.start & board->pieces[to_play ? BN : WN]) == 0)
		return (0);
	if ((1ULL << move.end & board->occupancy[to_play]) != 0)
		return (0);
	if ((1ULL << move.end & g_knight_attacks[move.start]) != 0)
		return (1);
	return (0);
}
