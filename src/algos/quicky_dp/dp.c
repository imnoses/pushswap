/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   dp.c                                              :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: spuschma <spuschma@student.42vienna.com>  #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/11/29 11:26:49 by spuschma         #+#    #+#              */
/*   Updated: 2026/11/29 12:59:51 by spuschma        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "chunks.h"
#include "libft.h"
#include "locations.h"
#include "pivots.h"
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>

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
		cost += ns[part] * route_len(loc, dest_of(loc, part)) + get_cell(t,
				dest_of(loc, part), ns[part])->cost;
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

	t->cells = ft_calloc((t->n + 1) * LOCATION_COUNT, sizeof(t_dp_cell));
	if (!t->cells)
		return (0);
	i = 0;
	while (++i <= t->n)
	{
		loc = -1;
		while (++loc < LOCATION_COUNT)
		{
			if (i == 1)
			{
				get_cell(t, loc, i)->cost = route_len(loc, L_A_TOP);
				continue ;
			}
			fill_cell(t, loc, i);
		}
	}
	return (1);
}
