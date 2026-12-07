/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   ksort.c                                           :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: spuschma <spuschma@student.42vienna.com>  #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/12/07 17:05:11 by spuschma         #+#    #+#              */
/*   Updated: 2026/12/07 16:33:22 by spuschma        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */
#include "algos.h"
#include "greedy_insertion.h"
#include "push_swap.h"
#include "stack.h"

// Windowed k-sort. Pushes everything to b, then pulls the maximum back.
// Elements below the window sink to the bottom of b, so the maximum is
// always close to the top and a pull never needs more than ~k rotations.

static int	sqrt_int(int n)
{
	int	r;

	r = 0;
	while ((r + 1) * (r + 1) <= n)
		r++;
	return (r);
}

// Finds the 2nd highest position, skipping the given index.
static int	position_of_second(t_stack *s, int skip)
{
	size_t	i;
	int		best;
	int		best_idx;

	best = -1;
	best_idx = -1;
	i = -1;
	while (++i < s->size)
	{
		if ((int)i != skip && st_at(s, i) > best)
		{
			best = st_at(s, i);
			best_idx = (int)i;
		}
	}
	return (best_idx);
}

// Values <= i + k are pushed to b. <= i also get rotated to the bottom
static void	ksort_push(t_data *d, int k)
{
	int	i;

	i = 0;
	while (d->a.size)
	{
		if (st_at(&d->a, 0) <= i + k)
		{
			op_pb(d);
			if (st_at(&d->b, 0) <= i && d->b.size > 1)
				op_rb(d);
			i++;
		}
		else
			op_ra(d);
	}
}

// Pulls back the highest or 2nd highest from b, whichever one is closer.
// If it pulls the 2nd highest first, then it pulls the highest and runs sa.
static void	pull_step(t_data *d)
{
	int	max;
	int	second;

	max = position_of_max(&d->b);
	second = position_of_second(&d->b, max);
	if (second >= 0 && cost_of_rotate_to(d->b, second)
		+ 1 < cost_of_rotate_to(d->b, max))
	{
		rotate_b_to(d, second);
		op_pa(d);
		rotate_b_to(d, position_of_max(&d->b));
		op_pa(d);
		op_sa(d);
		return ;
	}
	rotate_b_to(d, max);
	op_pa(d);
}

// Below ~40 elements greedy_insertion beats this algo.
// sqrt{n} * 8/5 is a magic number from finetuning.
int	ksort(t_data *d)
{
	if (is_sorted(d))
		return (1);
	if (d->n < 40)
		return (greedy_insertion(d));
	ksort_push(d, sqrt_int((int)d->n) * 8 / 5);
	while (d->b.size)
		pull_step(d);
	return (1);
}
