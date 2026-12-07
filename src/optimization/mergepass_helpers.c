/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   mergepass_helpers.c                               :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: spuschma <spuschma@student.42vienna.com>  #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/12/07 12:31:49 by spuschma         #+#    #+#              */
/*   Updated: 2026/12/07 13:47:27 by spuschma        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
#include <stddef.h>
#include <stdlib.h>

static t_op	inverse(t_op op, int cancel_pushes)
{
	if (op == SA)
		return (SA);
	if (op == SB)
		return (SB);
	if (op == SS)
		return (SS);
	if (op == PA && cancel_pushes)
		return (PB);
	if (op == PB && cancel_pushes)
		return (PA);
	if (op == RA)
		return (RRA);
	if (op == RB)
		return (RRB);
	if (op == RR)
		return (RRR);
	if (op == RRA)
		return (RA);
	if (op == RRB)
		return (RB);
	if (op == RRR)
		return (RR);
	return (NO_OP);
}

void	cancel_opposites(unsigned char *ops, size_t *len, int cancel_pushes)
{
	size_t	i;
	size_t	done;

	done = 0;
	i = -1;
	while (++i < *len)
	{
		if (done > 0 && ops[done - 1] == inverse(ops[i], cancel_pushes))
			done--;
		else
			ops[done++] = ops[i];
	}
	*len = done;
}

// splits the ops into ops on A and ops on B. SS is split into SA and SB ...
void	split_ops(const t_ops *ops, unsigned char *a_b_ops[2],
		size_t a_b_len[2])
{
	size_t			i;
	size_t			a_i;
	size_t			b_i;
	unsigned char	x;

	a_i = 0;
	b_i = 0;
	i = -1;
	while (++i < ops->len)
	{
		x = ops->buf[i];
		if (x == SS || x == RR || x == RRR)
		{
			a_b_ops[0][a_i++] = x - 2;
			a_b_ops[1][b_i++] = x - 1;
		}
		if (x == PA || x == PB || x == SA || x == RA || x == RRA)
			a_b_ops[0][a_i++] = x;
		if (x == PA || x == PB || x == SB || x == RB || x == RRB)
			a_b_ops[1][b_i++] = x;
	}
	a_b_len[0] = a_i;
	a_b_len[1] = b_i;
}
