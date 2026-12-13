/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   selector.c                                        :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: spuschma <spuschma@student.42vienna.com>  #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/11/27 15:51:41 by spuschma         #+#    #+#              */
/*   Updated: 2026/12/13 11:42:25 by spuschma        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "algos.h"
#include "greedy_insertion.h"
#include "push_swap.h"

const t_algo	*select_algo(t_data *d)
{
	static const t_algo	table[] = {
	{"Complex", C_N_LOG_N, quicky_dp},
	{"Medium", C_SQRT_N, ksort},
	{"Simple", C_QUADRATIC, greedy_insertion},
	};

	if (d->strategy == F_COMPL)
		return (&table[0]);
	if (d->strategy == F_MEDIU)
		return (&table[1]);
	if (d->strategy == F_SIMPL)
		return (&table[2]);
	if (d->strategy == F_ADAPT)
	{
		if (d->disorder < 2000)
			return (&table[2]);
		if (d->disorder < 5000)
			return (&table[1]);
		return (&table[0]);
	}
	return (&table[0]);
}
