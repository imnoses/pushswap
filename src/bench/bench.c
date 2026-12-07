/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   bench.c                                           :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: spuschma <spuschma@student.42vienna.com>  #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/11/27 16:28:46 by spuschma         #+#    #+#              */
/*   Updated: 2026/12/07 17:55:11 by paziehen        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "algos.h"
#include "bench.h"
#include "libft.h"
#include "push_swap.h"

void	print_bench(t_data *d, const t_algo *algo)
{
	(void)d;
	(void)algo;
	printferr("[bench] total_ops: %u\n", (unsigned int)d->ops.len);
}
