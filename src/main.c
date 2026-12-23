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
#include <stdio.h>
#include <string.h>

// -1 if the argument is not recognized, SIDE_EOF on Ctrl-D
static int	choose_side(int argc, char **argv)
{
	if (argc < 2)
		return (get_side());
	if (!strcmp(argv[1], "white"))
		return (WHITE);
	if (!strcmp(argv[1], "black"))
		return (BLACK);
	return (-1);
}

// ./vogga1 [white | black]; without an argument, the side is asked for
int	main(int argc, char **argv)
{
	t_bitboard	*board;
	int			player;

	player = argc > 2 ? -1 : choose_side(argc, argv);
	if (player == SIDE_EOF)
	{
		printf("\n");
		return (0);
	}
	if (player == -1)
	{
		fprintf(stderr, "usage: %s [white | black]\n", argv[0]);
		return (1);
	}
	board = init_board();
	if (!board)
		return (1);
	game_loop(board, player);
	free(board);
	return (0);
}
