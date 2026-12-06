/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   leaf_bfs_structure.c                              :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: spuschma <spuschma@student.42vienna.com>  #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/12/06 10:12:32 by spuschma         #+#    #+#              */
/*   Updated: 2026/12/06 10:43:06 by spuschma        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "leaf.h"
#include "libft.h"
#include <stdlib.h>

void	bfs_free(t_bfs *b)
{
	free(b->dist);
	free(b->queue);
}

void	bfs_push(t_bfs *b, unsigned int leaf_encoding, unsigned char distance)
{
	b->dist[leaf_encoding] = distance;
	b->queue[b->tail] = leaf_encoding;
	b->tail++;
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
	bfs_push(b, leaf_encoding, 0);
}

int	bfs_init(t_bfs *b, int m)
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
	return (1);
}
