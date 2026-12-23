#include "ai.h"
#include "bitboard.h"
#include "rules.h"

t_move	best_move(t_bitboard *board, int depth)
{
	t_move_list	move_list;
	t_bitboard	board_copy;
	int			cur_eval;
	int			white_to_move;
	int			best;
	t_move		chosen;

	white_to_move = !(board->turn % 2);
	best = white_to_move ? -INF_SCORE : INF_SCORE;
	gen_legal_moves(board, &move_list);
	for (int i = 0; i < move_list.count; i++)
	{
		board_copy = *board;
		play_move(&board_copy, move_list.moves[i]);
		if (white_to_move)
			cur_eval = minimax(&board_copy, depth - 1, best, INF_SCORE);
		else
			cur_eval = minimax(&board_copy, depth - 1, -INF_SCORE, best);
		if ((white_to_move && cur_eval > best) || (!white_to_move
				&& cur_eval < best))
		{
			best = cur_eval;
			chosen = move_list.moves[i];
		}
	}
	return (chosen);
}
