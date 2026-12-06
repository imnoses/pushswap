/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   greedy_cost.c                                     :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: paziehen <paziehen@student.42vienna.com>  #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/11/28 21:10:56 by paziehen         #+#    #+#              */
/*   Updated: 2026/12/05 16:03:52 by paziehen        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "algos.h"
#include "greedy_insertion.h"

t_cost	get_cost(t_data *d, int idx)
{
	int		candidate;
	int		target;
	t_cost	cost;

	candidate = st_at(&d->a, idx);
	cost.idx = idx;
	cost.cost_a = cost_of_rotate_to(d->a, idx);
	if (!d->b.size)
		cost.cost_b = 0;
	else
	{
		target = target_in_b(&d->b, candidate);
		cost.cost_b = cost_of_rotate_to(d->b, target);
	}
	cost.cost_total = cost.cost_a + cost.cost_b;
	return (cost);
}

t_cost	get_cheapest(t_data *d)
{
	t_cost	cheapest;
	t_cost	recent;
	size_t	i;

	i = 0;
	cheapest = get_cost(d, (int)i);
	while (++i < d->a.size)
	{
		recent = get_cost(d, (int)i);
		if (recent.cost_total < cheapest.cost_total)
			cheapest = recent;
	}
	return (cheapest);
}
