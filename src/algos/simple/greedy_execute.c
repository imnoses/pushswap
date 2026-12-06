/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   greedy_execute.c                                  :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: paziehen <paziehen@student.42vienna.com>  #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/12/05 16:06:36 by paziehen         #+#    #+#              */
/*   Updated: 2026/12/05 17:49:35 by paziehen        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "algos.h"
#include "greedy_insertion.h"

int	greedy_execute(t_data *d, t_cost cheapest)
{
	int	value_best;
	int	target_b;

	value_best = st_at(&d->a, (size_t)cheapest.idx);
	if (d->b.size)
	{
		target_b = target_in_b(&d->b, value_best);
		if (!rotate_b_to(d, target_b))
			return (0);
	}
	if (!rotate_a_to(d, cheapest.idx))
		return (0);
	if (!op_pb(d))
		return (0);
	return (1);
}
