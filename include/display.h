// Board rendering in the terminal (src/display/)

#ifndef DISPLAY_H
# define DISPLAY_H
# include "bitboard.h"

/* src/display/print_board.c: flipped = 1 -> seen from black's side */
void				print_board(t_bitboard *board, int flipped);

#endif
