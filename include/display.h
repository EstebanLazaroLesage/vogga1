// Board rendering in the terminal (src/display/)

#ifndef DISPLAY_H
# define DISPLAY_H
# include "bitboard.h"

// returned by get_side when the input is closed (Ctrl-D)
# define SIDE_EOF -2

/* src/display/read_line.c: 0 on Ctrl-D */
int					read_line(char *line, int size);

/* src/display/get_side.c: asks for WHITE or BLACK, SIDE_EOF on Ctrl-D */
int					get_side(void);

/* src/display/print_board.c: flipped = 1 -> seen from black's side */
void				print_board(t_bitboard *board, int flipped);

/* src/display/game_loop.c: player (WHITE or BLACK) against the AI, until the
   end of the game or Ctrl-D */
void				game_loop(t_bitboard *board, int player);

#endif
