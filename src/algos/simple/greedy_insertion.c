/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   greedy_insertion.c                                :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: paziehen <paziehen@student.42vienna.com>  #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/11/28 17:00:26 by paziehen         #+#    #+#              */
/*   Updated: 2026/12/06 17:34:50 by paziehen        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "algos.h"
#include "greedy_insertion.h"

static int	push_to_three(t_data *d)
{
	int		seed;
	t_cost	cheapest;

	seed = 3;
	while (--seed)
		if (!op_pb(d))
			return (0);
	while (d->a.size > 3)
	{
		cheapest = get_cheapest(d);
		if (!greedy_execute(d, cheapest))
			return (0);
	}
	return (1);
}

static int	spush_back(t_data *d)
{
	if (!rotate_b_to(d, position_of_max(&d->b)))
		return (0);
	while (d->b.size)
	{
		if (!rotate_a_to(d, target_in_a(&d->a, st_at(&d->b, 0))))
			return (0);
		if (!op_pa(d))
			return (0);
	}
	return (1);
}

int	greedy_insertion(t_data *d)
{
	if (is_sorted(d))
		return (1);
	if (d->a.size <= 3)
		return (sort_small(d));
	if (!push_to_three(d))
		return (0);
	if (!sort_small(d))
		return (0);
	if (!spush_back(d))
		return (0);
	if (!rotate_a_to(d, position_of_min(&d->a)))
		return (0);
	return (1);
}
