/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   quicky_dp.c                                       :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: spuschma <spuschma@student.42vienna.com>  #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/11/27 16:41:44 by spuschma         #+#    #+#              */
/*   Updated: 2026/12/06 23:37:09 by spuschma        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

/**
 * 3 way quicksort with DP for determining ideal pivots.
 * Solves any input in O(nlogn) Ops.
 * Provably below 700 Ops for n = 100 and 5500 for n = 500.
 */

#include "chunks.h"
#include "leaf.h"
#include "locations.h"
#include "pivots.h"
#include "push_swap.h"

int	quicky_dp(t_data *d)
{
	t_chunk		everything;
	t_dp_table	t;
	int			ret;
	t_bfs		bfs_array[K_LEAF];

	t.n = d->n;
	if (!build_dp_table(&t))
		return (0);
	if (!init_bfs_array(bfs_array))
		return (free_bfs_array(bfs_array), free_dp_table(&t), 0);
	everything.loc = L_A_TOP;
	everything.lo = 0;
	everything.size = d->n;
	ret = sort_chunk(d, everything, &t, bfs_array);
	free_dp_table(&t);
	free_bfs_array(bfs_array);
	return (ret);
}
