// The AI (src/ai/): piece values and piece-square tables, in centipawns

#ifndef AI_H
# define AI_H
# include "bitboard.h"

// value of each piece (the king does not count)
# define PAWN_VALUE 100
# define KNIGHT_VALUE 320
# define BISHOP_VALUE 330
# define ROOK_VALUE 500
# define QUEEN_VALUE 900
# define INF_SCORE 1000000
# define MATE_SCORE 100000
# define AI_DEPTH 6

static const int	g_values[12] = {PAWN_VALUE, KNIGHT_VALUE, BISHOP_VALUE,
		ROOK_VALUE, QUEEN_VALUE, 0, -PAWN_VALUE, -KNIGHT_VALUE, -BISHOP_VALUE,
		-ROOK_VALUE, -QUEEN_VALUE, 0};

// Piece-square tables: bonus or penalty depending on the piece's square.
// Values from Tomasz Michniewski's "Simplified Evaluation Function"
// (chessprogramming.org).
//
// ORIENTATION: written like a board seen from white's side, RANK 8 FIRST
// (index 0 = a8, index 63 = h1). Our board has a1 = 0, so:
//   white piece on a square: read the table at square ^ 56 (flips the rank)
//   black piece on a square: read the table at square (automatic mirror)
// static: each .c that includes this file gets its own copy.

static const int	g_pawn_table[64] = {0, 0, 0, 0, 0, 0, 0, 0, 50, 50, 50, 50,
		50, 50, 50, 50, 10, 10, 20, 30, 30, 20, 10, 10, 5, 5, 10, 25, 25, 10, 5,
		5, 0, 0, 0, 20, 20, 0, 0, 0, 5, -5, -10, 0, 0, -10, -5, 5, 5, 10, 10,
		-20, -20, 10, 10, 5, 0, 0, 0, 0, 0, 0, 0, 0};

static const int	g_knight_table[64] = {-50, -40, -30, -30, -30, -30, -40,
		-50, -40, -20, 0, 0, 0, 0, -20, -40, -30, 0, 10, 15, 15, 10, 0, -30,
		-30, 5, 15, 20, 20, 15, 5, -30, -30, 0, 15, 20, 20, 15, 0, -30, -30, 5,
		10, 15, 15, 10, 5, -30, -40, -20, 0, 5, 5, 0, -20, -40, -50, -40, -30,
		-30, -30, -30, -40, -50};

static const int	g_bishop_table[64] = {-20, -10, -10, -10, -10, -10, -10,
		-20, -10, 0, 0, 0, 0, 0, 0, -10, -10, 0, 5, 10, 10, 5, 0, -10, -10, 5,
		5, 10, 10, 5, 5, -10, -10, 0, 10, 10, 10, 10, 0, -10, -10, 10, 10, 10,
		10, 10, 10, -10, -10, 5, 0, 0, 0, 0, 5, -10, -20, -10, -10, -10, -10,
		-10, -10, -20};

static const int	g_rook_table[64] = {0, 0, 0, 0, 0, 0, 0, 0, 5, 10, 10, 10,
		10, 10, 10, 5, -5, 0, 0, 0, 0, 0, 0, -5, -5, 0, 0, 0, 0, 0, 0, -5, -5,
		0, 0, 0, 0, 0, 0, -5, -5, 0, 0, 0, 0, 0, 0, -5, -5, 0, 0, 0, 0, 0, 0,
		-5, 0, 0, 0, 5, 5, 0, 0, 0};

static const int	g_queen_table[64] = {-20, -10, -10, -5, -5, -10, -10, -20,
		-10, 0, 0, 0, 0, 0, 0, -10, -10, 0, 5, 5, 5, 5, 0, -10, -5, 0, 5, 5, 5,
		5, 0, -5, 0, 0, 5, 5, 5, 5, 0, -5, -10, 5, 5, 5, 5, 5, 0, -10, -10, 0,
		5, 0, 0, 0, 0, -10, -20, -10, -10, -5, -5, -10, -10, -20};

// king in the middlegame: sheltered behind its pawns (after castling)
static const int	g_king_middle_table[64] = {-30, -40, -40, -50, -50, -40,
		-40, -30, -30, -40, -40, -50, -50, -40, -40, -30, -30, -40, -40, -50,
		-50, -40, -40, -30, -30, -40, -40, -50, -50, -40, -40, -30, -20, -30,
		-30, -40, -40, -30, -30, -20, -10, -20, -20, -20, -20, -20, -20, -10,
		20, 20, 0, 0, 0, 0, 20, 20, 20, 30, 10, 0, 0, 10, 30, 20};

// king in the endgame: comes to the center
static const int	g_king_end_table[64] = {-50, -40, -30, -20, -20, -30, -40,
		-50, -30, -20, -10, 0, 0, -10, -20, -30, -30, -10, 20, 30, 30, 20, -10,
		-30, -30, -10, 30, 40, 40, 30, -10, -30, -30, -10, 30, 40, 40, 30, -10,
		-30, -30, -10, 20, 30, 30, 20, -10, -30, -30, -30, 0, 0, 0, 0, -30, -30,
		-50, -30, -30, -30, -30, -30, -30, -50};

int					eval(t_bitboard *board);
int					minimax(t_bitboard *board, int depth, int alpha, int beta);
/* the game must not be over: there must be at least one legal move */
t_move				best_move(t_bitboard *board, int depth);
int					quiescence(t_bitboard *board, int alpha, int beta);

#endif
