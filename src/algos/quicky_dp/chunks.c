/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   chunks.c                                          :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: spuschma <spuschma@student.42vienna.com>  #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/11/28 15:14:17 by spuschma         #+#    #+#              */
/*   Updated: 2026/12/07 00:00:23 by spuschma        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "chunks.h"
#include "leaf.h"
#include "locations.h"
#include "pivots.h"
#include "push_swap.h"
#include <stddef.h>

t_part	determine_part(t_chunk chunk, t_split split, int rank)
{
	rank -= chunk.lo;
	if (rank < (int)split.n_low)
		return (P_LOW);
	if (rank < (int)(split.n_low + split.n_mid))
		return (P_MID);
	return (P_HIGH);
}

t_location	dest_of(t_location from, t_part part)
{
	static const t_location	table[LOC_COUNT][3] = {
	{L_B_BOT, L_B_TOP, L_A_BOT},
	{L_B_BOT, L_B_TOP, L_A_TOP},
	{L_B_BOT, L_A_BOT, L_A_TOP},
	{L_B_TOP, L_A_BOT, L_A_TOP},
	};

	return (table[from][part]);
}

static void	fill_chunks(t_chunk c, t_split s, t_chunk out[3])
{
	out[P_LOW].loc = dest_of(c.loc, P_LOW);
	out[P_LOW].lo = c.lo;
	out[P_LOW].size = s.n_low;
	out[P_MID].loc = dest_of(c.loc, P_MID);
	out[P_MID].lo = c.lo + s.n_low;
	out[P_MID].size = s.n_mid;
	out[P_HIGH].loc = dest_of(c.loc, P_HIGH);
	out[P_HIGH].lo = c.lo + s.n_low + s.n_mid;
	out[P_HIGH].size = c.size - (s.n_low + s.n_mid);
}

int	split_chunk(t_data *d, t_chunk c, t_split s, t_chunk out[3])
{
	size_t	i;
	int		value;
	t_part	part;

	fill_chunks(c, s, out);
	i = -1;
	while (++i < c.size)
	{
		value = loc_at(d, c.loc, 0);
		part = determine_part(c, s, value);
		if (!run_route(d, c.loc, out[part].loc))
			return (0);
	}
	return (1);
}

int	sort_chunk(t_data *d, t_chunk c, t_dp_table *t, t_bfs bfs_array[K_LEAF])
{
	t_chunk	chunks[3];
	t_split	s;

	if (c.size == 0)
		return (1);
	(void)"If a chunk is the whole stack it can be treated as being on top";
	if (c.loc == L_A_BOT && d->a.size == c.size)
		c.loc = L_A_TOP;
	if (c.loc == L_B_BOT && d->b.size == c.size)
		c.loc = L_B_TOP;
	if (c.size <= K_LEAF)
		return (bfs_solve(d, &c, bfs_array), 1);
	s = get_dp_split(t, c.loc, c.size);
	if (!split_chunk(d, c, s, chunks))
		return (0);
	if (!sort_chunk(d, chunks[P_HIGH], t, bfs_array))
		return (0);
	if (!sort_chunk(d, chunks[P_MID], t, bfs_array))
		return (0);
	if (!sort_chunk(d, chunks[P_LOW], t, bfs_array))
		return (0);
	return (1);
}
