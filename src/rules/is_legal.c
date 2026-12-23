#include "rules.h"

// 1 if the king of this side (WHITE or BLACK) is attacked
int	in_check(t_bitboard *board, int side)
{
	t_bb	king;

	king = board->pieces[side ? BK : WK];
	if (king == 0)
		return (0);
	return (is_attacked(board, __builtin_ctzll(king), !side));
}

// 1 if the piece on the start square can make this move
static int	piece_moves(t_bitboard *board, t_move move)
{
	switch (get_piece(board, move.start))
	{
	case WP:
	case BP:
		return (pawn_moves(board, move));
	case WN:
	case BN:
		return (knight_moves(board, move));
	case WB:
	case BB:
		return (bishop_moves(board, move));
	case WR:
	case BR:
		return (rook_moves(board, move));
	case WQ:
	case BQ:
		return (queen_moves(board, move));
	case WK:
	case BK:
		return (king_moves(board, move));
	default:
		return (0);
	}
}

// 1 if the move does not leave its own king in check (played on a copy).
// Does not check that the piece can make this move.
int	is_king_safe(t_bitboard *board, t_move move)
{
	t_bitboard	copy;

	copy = *board;
	play_move(&copy, move);
	return (!in_check(&copy, board->turn % 2));
}

// full check, for a move that can be anything (typed by the player)
int	is_legal(t_bitboard *board, t_move move)
{
	return (piece_moves(board, move) && is_king_safe(board, move));
}

// no legal move: CHECKMATE if the king is attacked, STALEMATE otherwise
t_game_state	game_state(t_bitboard *board)
{
	t_move	move;

	for (move.start = 0; move.start < 64; move.start++)
	{
		for (move.end = 0; move.end < 64; move.end++)
		{
			if (is_legal(board, move))
				return (ONGOING);
		}
	}
	return (in_check(board, board->turn % 2) ? CHECKMATE : STALEMATE);
}
