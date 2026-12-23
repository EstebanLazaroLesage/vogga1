#include "ai.h"
#include "bitboard.h"
#include "rules.h"

void	sort_moves(t_bitboard *board, t_move_list *move_list)
{
	int		scores[MAX_MOVES];
	int		count;
	int		score;
	int		j;
	t_move	move;

	count = 0;
	for (int i = 0; i < move_list->count; i++)
	{
		move = move_list->moves[i];
		score = 10 * (get_piece(board, move.end) % 6) - get_piece(board,
				move.start) % 6;
		// insertion sort: shift the lower scores to the right
		for (j = count; j > 0 && scores[j - 1] < score; j--)
		{
			scores[j] = scores[j - 1];
			move_list->moves[j] = move_list->moves[j - 1];
		}
		scores[j] = score;
		move_list->moves[j] = move;
		count++;
	}
	move_list->count = count;
}

int	minimax(t_bitboard *board, int depth, int alpha, int beta)
{
	int			extremum;
	t_move_list	move_list;
	t_bitboard	copy;
	int			cur_eval;

	if (!depth)
		return (quiescence(board, alpha, beta));
	gen_legal_moves(board, &move_list);
	if (move_list.count == 0)
	{
		if (in_check(board, board->turn % 2))
			return (board->turn % 2 ? MATE_SCORE + depth : -(MATE_SCORE
					+ depth));
		return (0);
	}
	sort_moves(board, &move_list);
	if (!(board->turn % 2))
	{
		extremum = -INF_SCORE;
		for (int i = 0; i < move_list.count; i++)
		{
			copy = *board;
			play_move(&copy, move_list.moves[i]);
			cur_eval = minimax(&copy, depth - 1, alpha, beta);
			extremum = cur_eval > extremum ? cur_eval : extremum;
			alpha = cur_eval > alpha ? cur_eval : alpha;
			if (beta <= alpha)
				break ;
		}
	}
	else
	{
		extremum = INF_SCORE;
		for (int i = 0; i < move_list.count; i++)
		{
			copy = *board;
			play_move(&copy, move_list.moves[i]);
			cur_eval = minimax(&copy, depth - 1, alpha, beta);
			extremum = cur_eval < extremum ? cur_eval : extremum;
			beta = cur_eval < beta ? cur_eval : beta;
			if (beta <= alpha)
				break ;
		}
	}
	return (extremum);
}
