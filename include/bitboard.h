#ifndef BITBOARDS_H
# define BITBOARDS_H
# include <libc.h>
# include <stdint.h>
# include <stdlib.h>

// BW : black and white pieces (the entire board)
enum
{
	WP,
	WN,
	WB,
	WR,
	WQ,
	WK,
	BP,
	BN,
	BB,
	BR,
	BQ,
	BK,
	BW
};

// index of each side in occupancy and g_pawn_attacks
enum
{
	WHITE,
	BLACK
};

# define NB_BB 13

typedef uint64_t	t_bb;

typedef struct s_castle
{
	int				long_castle;
	int				castle;
}					t_castle;

typedef struct s_bitboard
{
	t_bb			pieces[NB_BB];
	t_bb			occupancy[2];
	int				turn;
	int				en_passant;
	t_castle		white_castle;
	t_castle		black_castle;
}					t_bitboard;

typedef struct s_move
{
	int				start;
	int				end;
}					t_move;

t_bitboard			*init_board(void);
int					get_piece(t_bitboard *board, int index);
void				play_move(t_bitboard *board, t_move move);
t_bb				slide_attacks(t_bitboard *board, int square,
						const int dir[][2]);
int					is_attacked(t_bitboard *board, int square, int by_white);
#endif
