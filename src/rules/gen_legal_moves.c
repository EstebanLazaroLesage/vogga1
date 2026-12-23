#include "bitboard.h"
#include "directions.h"
#include "rules.h"

// Add the move to the list, unless it leaves its own king in check
static void	add_move(t_bitboard *board, t_move_list *move_list, t_move move)
{
	if (move_list->count >= MAX_MOVES || !is_king_safe(board, move))
		return ;
	move_list->moves[move_list->count] = move;
	move_list->count++;
}

static t_move	make_move(int start, int end)
{
	t_move	move;

	move.start = start;
	move.end = end;
	return (move);
}

static void	gen_knights_moves(t_bitboard *board, t_move_list *move_list,
		t_bb allowed)
{
	t_bb	knights;
	t_bb	moves;
	int		end;
	int		start;

	knights = board->pieces[board->turn % 2 ? BN : WN];
	while (knights != 0)
	{
		start = __builtin_ctzll(knights);
		moves = g_knight_attacks[start] & allowed;
		while (moves != 0)
		{
			end = __builtin_ctzll(moves);
			add_move(board, move_list, make_move(start, end));
			moves &= moves - 1;
		}
		knights &= knights - 1;
	}
}

static void	gen_slide_moves(t_bitboard *board, t_move_list *move_list,
		t_bb allowed, const int dir[][2], int piece)
{
	t_bb	slide;
	t_bb	moves;
	int		start;
	int		end;

	slide = board->pieces[piece];
	while (slide != 0)
	{
		start = __builtin_ctzll(slide);
		moves = slide_attacks(board, start, dir) & allowed;
		while (moves != 0)
		{
			end = __builtin_ctzll(moves);
			add_move(board, move_list, make_move(start, end));
			moves &= moves - 1;
		}
		slide &= slide - 1;
	}
}

static void	gen_pawn_moves(t_bitboard *board, t_move_list *move_list,
		t_bb allowed)
{
	t_bb	pawns;
	t_bb	moves;
	int		start;
	int		end;

	pawns = board->pieces[board->turn % 2 ? BP : WP];
	while (pawns != 0)
	{
		start = __builtin_ctzll(pawns);
		moves = pawn_mask(board, start) & allowed;
		while (moves != 0)
		{
			end = __builtin_ctzll(moves);
			add_move(board, move_list, make_move(start, end));
			moves &= moves - 1;
		}
		pawns &= pawns - 1;
	}
}

// Castling only: king_moves checks the rights, the rook, the empty squares
// and the attacked squares
static void	gen_castle_moves(t_bitboard *board, t_move_list *move_list)
{
	int		home;
	t_move	move;

	home = board->turn % 2 ? 60 : 4;
	if ((1ULL << home & board->pieces[board->turn % 2 ? BK : WK]) == 0)
		return ;
	move = make_move(home, home + 2);
	if (king_moves(board, move))
		add_move(board, move_list, move);
	move = make_move(home, home - 2);
	if (king_moves(board, move))
		add_move(board, move_list, move);
}

static void	gen_king_moves(t_bitboard *board, t_move_list *move_list,
		t_bb allowed)
{
	t_bb	king;
	t_bb	moves;
	int		start;

	king = board->pieces[board->turn % 2 ? BK : WK];
	if (king == 0)
		return ;
	start = __builtin_ctzll(king);
	moves = g_king_attacks[start] & allowed;
	while (moves != 0)
	{
		add_move(board, move_list, make_move(start, __builtin_ctzll(moves)));
		moves &= moves - 1;
	}
}

// Fill the list with the legal moves ending on an allowed square, castling
// not included
static void	gen_moves(t_bitboard *board, t_move_list *move_list, t_bb allowed)
{
	int	to_play;

	to_play = board->turn % 2;
	move_list->count = 0;
	gen_pawn_moves(board, move_list, allowed);
	gen_knights_moves(board, move_list, allowed);
	gen_slide_moves(board, move_list, allowed, g_diagonals, to_play ? BB : WB);
	gen_slide_moves(board, move_list, allowed, g_lines, to_play ? BR : WR);
	gen_slide_moves(board, move_list, allowed, g_diagonals, to_play ? BQ : WQ);
	gen_slide_moves(board, move_list, allowed, g_lines, to_play ? BQ : WQ);
	gen_king_moves(board, move_list, allowed);
}

// Fill the list with every legal move of the side to play
void	gen_legal_moves(t_bitboard *board, t_move_list *move_list)
{
	gen_moves(board, move_list, ~board->occupancy[board->turn % 2]);
	gen_castle_moves(board, move_list);
}

// Same with the captures only, en passant not included (empty end square)
void	gen_capture(t_bitboard *board, t_move_list *move_list)
{
	gen_moves(board, move_list, board->occupancy[!(board->turn % 2)]);
}
