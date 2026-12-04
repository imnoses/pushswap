/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   leaf.h                                            :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: spuschma <spuschma@student.42vienna.com>  #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/11/29 15:45:31 by spuschma         #+#    #+#              */
/*   Updated: 2026/12/04 13:47:53 by spuschma        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#ifndef LEAF_H
# define LEAF_H

# include "locations.h"
// Must stay under 10 at all times
# define K_LEAF 6

typedef struct s_lstate
{
	unsigned char	e[K_LEAF];
	unsigned char	len[LOC_COUNT];
}					t_lstate;

typedef enum e_atom_kind
{
	ATOM_NONE,
	ATOM_SWAP,
	ATOM_MOVE
}					t_atom_kind;

typedef struct s_atom
{
	t_atom_kind		kind;
	t_location		from;
	t_location		to;
}					t_atom;

int					ls_off(const t_lstate *s, int list);

int					ls_apply(t_lstate *s, t_op op);

int					perm_rank(const unsigned char *e, int m);

void				perm_unrank(int rank, int m, unsigned char *e);

int					fact(int n);

#endif
