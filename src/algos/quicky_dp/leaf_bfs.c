/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   leaf_bfs_structure.c                              :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: spuschma <spuschma@student.42vienna.com>  #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/12/06 10:12:32 by spuschma         #+#    #+#              */
/*   Updated: 2026/12/06 23:39:54 by spuschma        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "leaf.h"
#include "libft.h"
#include <stdlib.h>

void	bfs_free(t_bfs *b)
{
	free(b->dist);
	free(b->queue);
	b->dist = NULL;
	b->queue = NULL;
}

static void	bfs_seed(t_bfs *b)
{
	t_lstate		leaf;
	int				i;
	unsigned int	leaf_encoding;

	i = -1;
	while (++i < b->m)
		leaf.e[i] = i;
	leaf.len[0] = b->m;
	leaf.len[1] = 0;
	leaf.len[2] = 0;
	leaf.len[3] = 0;
	leaf_encoding = ls_encode(&b->comp, &leaf);
	b->dist[leaf_encoding] = 0;
	b->queue[b->tail] = leaf_encoding;
	b->tail++;
}

/**
 * Visits a BFS state + op combination to see if a new state will be reached.
 * `state` is given by value so the callers version doesnt change.
 */
static void	bfs_visit(t_bfs *b, t_lstate state, t_op op, unsigned char distance)
{
	unsigned int	encoding;

	if (!ls_apply(&state, op))
		return ;
	encoding = ls_encode(&b->comp, &state);
	if (b->dist[encoding] == 255)
	{
		b->dist[encoding] = distance;
		b->queue[b->tail] = encoding;
		b->tail++;
	}
}

static void	bfs_expand(t_bfs *b, unsigned int state_encoding)
{
	t_lstate		state;
	int				current_op;
	unsigned char	new_distance;

	new_distance = b->dist[state_encoding] + 1;
	ls_decode(&b->comp, state_encoding, &state);
	current_op = -1;
	while (++current_op < OP_COUNT)
		bfs_visit(b, state, current_op, new_distance);
}

int	run_leaf_bfs(t_bfs *b, int m)
{
	comp_build(&b->comp, m);
	b->m = m;
	b->total = fact(m) * b->comp.count;
	b->dist = malloc(b->total * sizeof(unsigned char));
	b->queue = malloc(b->total * sizeof(unsigned int));
	if (!b->dist || !b->queue)
		return (bfs_free(b), 0);
	ft_memset(b->dist, 255, b->total * sizeof(unsigned char));
	b->head = 0;
	b->tail = 0;
	bfs_seed(b);
	while (b->head < b->tail)
		bfs_expand(b, b->queue[b->head++]);
	free(b->queue);
	b->queue = NULL;
	return (1);
}
