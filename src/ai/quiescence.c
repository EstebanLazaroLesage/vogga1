#include "ai.h"
#include "rules.h"

// Sort the captures, best first: biggest captured piece, then smallest
// attacker (piece indexes go from pawn = 0 to king = 5)
static void	sort_captures(t_bitboard *board, t_move_list *move_list)
{
	int		scores[MAX_MOVES];
	int		score;
	int		j;
	t_move	move;

	for (int i = 0; i < move_list->count; i++)
	{
		move = move_list->moves[i];
		score = 10 * (get_piece(board, move.end) % 6)
			- get_piece(board, move.start) % 6;
		// insertion sort: shift the lower scores to the right
		for (j = i; j > 0 && scores[j - 1] < score; j--)
		{
			scores[j] = scores[j - 1];
			move_list->moves[j] = move_list->moves[j - 1];
		}
		scores[j] = score;
		move_list->moves[j] = move;
	}
}

int	quiescence(t_bitboard *board, int alpha, int beta)
{
	int			cur_eval;
	int			best;
	t_bitboard	copy;
	t_move_list	move_list;

	cur_eval = eval(board);
	best = cur_eval;
	if (!(board->turn % 2))
	{
		if (best >= beta)
			return (best);
		alpha = best > alpha ? best : alpha;
	}
	else
	{
		if (best <= alpha)
			return (best);
		beta = best < beta ? best : beta;
	}
	gen_capture(board, &move_list);
	sort_captures(board, &move_list);
	if (!(board->turn % 2))
	{
		for (int i = 0; i < move_list.count; i++)
		{
			copy = *board;
			play_move(&copy, move_list.moves[i]);
			cur_eval = quiescence(&copy, alpha, beta);
			best = cur_eval > best ? cur_eval : best;
			alpha = cur_eval > alpha ? cur_eval : alpha;
			if (beta <= alpha)
				break ;
		}
	}
	else
	{
		for (int i = 0; i < move_list.count; i++)
		{
			copy = *board;
			play_move(&copy, move_list.moves[i]);
			cur_eval = quiescence(&copy, alpha, beta);
			best = cur_eval < best ? cur_eval : best;
			beta = cur_eval < beta ? cur_eval : beta;
			if (beta <= alpha)
				break ;
		}
	}
	return (best);
}
