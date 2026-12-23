// The rules of the game: is a move allowed? (src/rules/)

#ifndef RULES_H
# define RULES_H
# include "bitboard.h"

// ONGOING = 0: "if (game_state(...))" is true for any end of game
typedef enum e_game_state
{
	ONGOING,
	CHECKMATE,
	STALEMATE
}				t_game_state;

# define MAX_MOVES 256

typedef struct s_move_list
{
	t_move		moves[MAX_MOVES];
	int			count;
}				t_move_list;

/* src/rules/moves/: 1 if the piece can make this move, own king ignored */
int				pawn_moves(t_bitboard *board, t_move move);
int				knight_moves(t_bitboard *board, t_move move);
int				bishop_moves(t_bitboard *board, t_move move);
int				rook_moves(t_bitboard *board, t_move move);
int				queen_moves(t_bitboard *board, t_move move);
int				king_moves(t_bitboard *board, t_move move);

/* src/rules/moves/: mask of the end squares of the piece on square,
   own king ignored */
t_bb			pawn_mask(t_bitboard *board, int square);

/* src/rules/is_legal.c */
int				in_check(t_bitboard *board, int side);
int				is_king_safe(t_bitboard *board, t_move move);
int				is_legal(t_bitboard *board, t_move move);
t_game_state	game_state(t_bitboard *board);
void			gen_legal_moves(t_bitboard *board, t_move_list *move_list);
void			gen_capture(t_bitboard *board, t_move_list *move_list);

#endif
