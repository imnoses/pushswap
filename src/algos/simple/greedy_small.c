/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   greedy_small.c                                    :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: paziehen <paziehen@student.42vienna.com>  #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/12/05 20:18:48 by paziehen         #+#    #+#              */
/*   Updated: 2026/12/05 22:17:57 by paziehen        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "algos.h"
#include "greedy_insertion.h"

int	sort_small(t_data *d)
{
	int	max;

	if (d->a.size == 2)
	{
		if (st_at(&d->a, 0) > st_at(&d->a, 1))
			if (!op_sa(d))
				return (0);
		return (1);
	}
	max = position_of_max(&d->a);
	if (max == 1)
	{
		if (!op_rra(d))
			return (0);
	}
	if (max == 0)
	{
		if (!op_ra(d))
			return (0);
	}
	if (st_at(&d->a, 0) > st_at(&d->a, 1))
		if (!op_sa(d))
			return (0);
	return (1);
}
