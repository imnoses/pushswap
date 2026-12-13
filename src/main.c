/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   push_swap.c                                       :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: spuschma <spuschma@student.42vienna.com>  #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/10/26 17:53:16 by spuschma         #+#    #+#              */
/*   Updated: 2026/12/12 14:08:13 by spuschma        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */
#include "algos.h"
#include "optimization.h"
#include "push_swap.h"
#include <stddef.h>

int	main(int argc, char **argv)
{
	t_data			*d;
	const t_algo	*algo;

	d = pars_args(argc, argv);
	algo = select_algo(d);
	exit_if(!algo->solve(d) || d->ops.error, d);
	optimize_ops_list(&d->ops);
	exit_if(!verify(d), d);
	exit_if(!print_ops(d->ops), d);
	if (d->is_bench)
		print_bench(d, algo);
	free_data(d);
}
