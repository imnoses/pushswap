/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   dp.c                                              :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: spuschma <spuschma@student.42vienna.com>  #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/11/29 11:26:49 by spuschma         #+#    #+#              */
/*   Updated: 2026/12/06 20:55:27 by spuschma        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "chunks.h"
#include "leaf.h"
#include "libft.h"
#include "locations.h"
#include "pivots.h"
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>

// Gives the average cost of sorting a chunk of size m given the location.
// The units are operations * LEAF_COST_SCALE cus fuck floating points.
//
// The table was pre calculated. I ran a BFS search at k=9, took the sum
// of all permutations per location at a given m, multiplied by
// LEAF_COST_SCALE (9!) and divided by the number of permutations at that m.
static size_t	scaled_avg_bfs_leaf_cost(size_t m, t_location loc)
{
	static const size_t	scaled_avg_cost[10][4] = {
	{0, 0, 0, 0},
	{0, 362880, 362880, 725760},
	{181440, 907200, 907200, 1451520},
	{1028160, 1693440, 1632960, 2237760},
	{2147040, 2570400, 2313360, 3054240},
	{3208464, 3516912, 3033072, 3928176},
	{4169088, 4524912, 3759840, 4851000},
	{5074488, 5582952, 4536000, 5808168},
	{5963706, 6683211, 5331582, 6793452},
	{6853063, 7816844, 6159131, 7801865},
	};

	return (scaled_avg_cost[m][loc]);
}

static size_t	calculate_cost(t_dp_table *t, t_location loc, size_t i,
		size_t ns[3])
{
	size_t	cost;
	t_part	part;

	if (ns[0] == i || ns[1] == i || ns[2] == i)
		return (SIZE_MAX);
	cost = 0;
	part = -1;
	while (++part < 3)
	{
		cost += ns[part] * route_len(loc, dest_of(loc, part)) * LEAF_COST_SCALE;
		cost += get_cell(t, dest_of(loc, part), ns[part])->cost;
	}
	return (cost);
}

static void	fill_cell(t_dp_table *t, t_location loc, size_t i)
{
	t_dp_cell	*cell;
	size_t		ns[3];
	size_t		cost;

	cell = get_cell(t, loc, i);
	cell->cost = SIZE_MAX;
	ns[P_LOW] = -1;
	while (++ns[P_LOW] < i)
	{
		ns[P_MID] = -1;
		while (++ns[P_MID] + ns[P_LOW] <= i)
		{
			ns[P_HIGH] = i - ns[P_LOW] - ns[P_MID];
			cost = calculate_cost(t, loc, i, ns);
			if (cost < cell->cost)
			{
				cell->cost = cost;
				cell->split.n_low = ns[P_LOW];
				cell->split.n_mid = ns[P_MID];
			}
		}
	}
}

int	build_dp_table(t_dp_table *t)
{
	t_location	loc;
	size_t		i;

	t->cells = ft_calloc((t->n + 1) * LOC_COUNT, sizeof(t_dp_cell));
	if (!t->cells)
		return (0);
	i = 0;
	while (++i <= t->n)
	{
		loc = -1;
		while (++loc < LOC_COUNT)
		{
			if (i <= K_LEAF)
				get_cell(t, loc, i)->cost = scaled_avg_bfs_leaf_cost(i, loc);
			else
				fill_cell(t, loc, i);
		}
	}
	return (1);
}
