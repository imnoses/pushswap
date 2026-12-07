/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   quicky_dp.c                                       :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: spuschma <spuschma@student.42vienna.com>  #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/11/27 16:41:44 by spuschma         #+#    #+#              */
/*   Updated: 2026/12/07 23:01:42 by spuschma        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

/**
 * 3 way quicksort with DP for determining ideal pivots.
 * Solves any input in O(nlogn) Ops.
 * Provably below 700 Ops for n = 100 and 5500 for n = 500.
 */

#include "chunks.h"
#include "greedy_insertion.h"
#include "leaf.h"
#include "locations.h"
#include "optimization.h"
#include "pivots.h"
#include "push_swap.h"
#include <stdlib.h>

static void	test_greedy(t_data *d)
{
	t_data	*copy;

	copy = copy_data(d);
	if (!copy)
		return ;
	rewind_data(copy);
	greedy_insertion(copy);
	optimize_ops_list(&copy->ops);
	optimize_ops_list(&d->ops);
	if (copy->ops.len < d->ops.len)
	{
		free(d->ops.buf);
		d->ops = copy->ops;
		copy->ops.buf = NULL;
	}
	free_data(copy);
}

int	quicky_dp(t_data *d)
{
	t_chunk		everything;
	t_dp_table	t;
	int			ret;
	t_bfs		bfs_array[K_LEAF];

	if (is_sorted(d))
		return (1);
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
	if (d->n <= 1000)
		test_greedy(d);
	return (ret);
}
