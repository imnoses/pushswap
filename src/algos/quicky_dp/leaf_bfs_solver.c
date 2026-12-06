/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   leaf_bfs_solver.c                                 :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: spuschma <spuschma@student.42vienna.com>  #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/12/06 17:50:42 by spuschma         #+#    #+#              */
/*   Updated: 2026/12/06 21:35:21 by spuschma        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "leaf.h"
#include "locations.h"
#include "push_swap.h"
#include <stddef.h>
#include <stdlib.h>

int	bfs_next_op(const t_bfs *b, t_lstate *s)
{
	t_lstate		tmp;
	int				op;
	unsigned char	distance;

	distance = b->dist[ls_encode(&b->comp, s)];
	op = -1;
	while (++op < OP_COUNT)
	{
		tmp = *s;
		ls_apply(&tmp, op);
		if (b->dist[ls_encode(&b->comp, &tmp)] == distance - 1)
			return (*s = tmp, op);
	}
	return (-1);
}

void	build_leaf_state(t_data *d, const t_chunk *chunk, t_lstate *state)
{
	size_t	i;

	i = -1;
	while (++i < chunk->size)
		state->e[i] = loc_at(d, chunk->loc, i) - chunk->lo;
	i = -1;
	while (++i < LOC_COUNT)
		state->len[i] = 0;
	state->len[chunk->loc] = chunk->size;
}

int	init_bfs_array(t_bfs bfs_array[K_LEAF])
{
	int	i;

	i = -1;
	while (++i < K_LEAF)
	{
		bfs_array[i].dist = NULL;
		bfs_array[i].queue = NULL;
	}
	i = -1;
	while (++i < K_LEAF)
		if (!run_leaf_bfs(&bfs_array[i], i + 1))
			return (0);
	return (1);
}

void	free_bfs_array(t_bfs bfs_array[K_LEAF])
{
	int	i;

	i = -1;
	while (++i < K_LEAF)
		bfs_free(&bfs_array[i]);
}

void	bfs_solve(t_data *d, t_chunk *chunk, t_bfs bfs_array[K_LEAF])
{
	t_lstate		state;
	t_bfs			*b;
	unsigned char	distance;

	if (chunk->size > K_LEAF || chunk->size == 0)
		return ;
	build_leaf_state(d, chunk, &state);
	b = &bfs_array[chunk->size - 1];
	distance = b->dist[ls_encode(&b->comp, &state)];
	while (distance--)
		get_op_fn(bfs_next_op(b, &state))(d);
}
