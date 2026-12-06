/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   leaf.h                                            :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: spuschma <spuschma@student.42vienna.com>  #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/11/29 15:45:31 by spuschma         #+#    #+#              */
/*   Updated: 2026/12/06 21:30:03 by spuschma        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#ifndef LEAF_H
# define LEAF_H

# include "locations.h"
// Must stay under 10 at all times
# define K_LEAF 7

// 9! so for every k <= 9, LEAF_COST_SCALE divides k!
# define LEAF_COST_SCALE 362880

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

// composition of lengths of the 4 locations
typedef struct s_comp
{
	int				m;
	int				count;
	unsigned char	id[K_LEAF + 1][K_LEAF + 1][K_LEAF + 1];
	unsigned char	len[(K_LEAF + 1) * (K_LEAF + 1) * (K_LEAF + 1)][LOC_COUNT];
}					t_comp;

typedef struct s_bfs
{
	t_comp			comp;
	int				m;
	unsigned int	total;
	unsigned char	*dist;
	unsigned int	*queue;
	unsigned int	head;
	unsigned int	tail;
}					t_bfs;

int					ls_off(const t_lstate *s, int list);

int					ls_apply(t_lstate *s, t_op op);

int					perm_rank(const unsigned char *e, int m);

void				perm_unrank(int rank, int m, unsigned char *e);

int					fact(int n);

void				comp_build(t_comp *comp, int m);

int					ls_encode(const t_comp *comp, const t_lstate *s);

void				ls_decode(const t_comp *comp, int n, t_lstate *s);

void				bfs_free(t_bfs *b);

int					run_leaf_bfs(t_bfs *b, int m);

void				bfs_solve(t_data *d, t_chunk *chunk,
						t_bfs bfs_array[K_LEAF]);

int					init_bfs_array(t_bfs bfs_array[K_LEAF]);

void				free_bfs_array(t_bfs bfs_array[K_LEAF]);

#endif
