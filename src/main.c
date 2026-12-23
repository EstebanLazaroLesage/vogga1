/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elazaro <esteban.lazaro-lesage@learner.42  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/23 08:25:29 by elazaro           #+#    #+#             */
/*   Updated: 2026/12/23 09:11:32 by elazaro          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "display.h"

// Program entry point
int	main(void)
{
	t_bitboard	*board;

	board = init_board();
	if (!board)
		return (1);
	print_board(board, 0);
	free(board);
	return (0);
}
