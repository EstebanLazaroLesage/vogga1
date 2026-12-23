#include "ai.h"
#include "display.h"
#include "rules.h"
#include <stdio.h>
#include <string.h>

// "e2" -> 12, -1 if it is not a square
static int	square_to_index(const char *sq)
{
	if (sq[0] < 'a' || sq[0] > 'h' || sq[1] < '1' || sq[1] > '8')
		return (-1);
	return ((sq[1] - '1') * 8 + sq[0] - 'a');
}

// reads "e2e4" into move; start = -1 if invalid. 0 on Ctrl-D, 1 otherwise
static int	read_move(t_move *move)
{
	char	line[16];

	move->start = -1;
	move->end = -1;
	printf("Enter move (e2e4): ");
	fflush(stdout);
	if (!read_line(line, sizeof(line)))
		return (0);
	if (strlen(line) != 4)
		return (1);
	move->end = square_to_index(line + 2);
	if (move->end >= 0)
		move->start = square_to_index(line);
	return (1);
}

// "AI played e7e5"
static void	print_ai_move(t_move move)
{
	printf(" AI played %c%d%c%d\n", 'a' + move.start % 8, move.start / 8 + 1,
		'a' + move.end % 8, move.end / 8 + 1);
}

// player (WHITE or BLACK) against the AI, until the end of the game or Ctrl-D.
// The board is seen from the player's side.
void	game_loop(t_bitboard *board, int player)
{
	t_move	move;
	t_move	ai_move;
	int		wrong_move;

	wrong_move = 0;
	ai_move.start = -1;
	while (1)
	{
		print_board(board, player == BLACK);
		if (wrong_move)
			printf(" === Wrong move ===\n");
		else if (board->turn % 2 == player && ai_move.start >= 0)
			print_ai_move(ai_move);
		if (game_state(board) != ONGOING)
			return ;
		if (board->turn % 2 != player)
		{
			ai_move = best_move(board, AI_DEPTH);
			play_move(board, ai_move);
			continue ;
		}
		if (!read_move(&move))
		{
			printf("\n");
			return ;
		}
		wrong_move = move.start < 0 || !is_legal(board, move);
		if (!wrong_move)
			play_move(board, move);
	}
}
