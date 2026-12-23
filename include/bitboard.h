/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bitboard.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elazaro <esteban.lazaro-lesage@learner.42  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/23 08:25:54 by elazaro           #+#    #+#             */
/*   Updated: 2026/12/23 10:20:01 by elazaro          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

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

# define NB_BB 13

typedef uint64_t	t_bb;

typedef struct s_bitboard
{
	t_bb			pieces[NB_BB];
	int				turn; 
}					t_bitboard;

typedef struct s_move
{
	int				start;
	int				end;
}					t_move;

t_bitboard			*init_board(void);
int					get_piece(t_bitboard *board, int index);
void				play_move(t_bitboard *board, t_move move);

#endif
