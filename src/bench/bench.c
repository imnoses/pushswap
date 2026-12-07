/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   bench.c                                           :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: spuschma <spuschma@student.42vienna.com>  #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/11/27 16:28:46 by spuschma         #+#    #+#              */
/*   Updated: 2026/12/07 19:05:42 by paziehen        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "algos.h"
#include "bench.h"
#include "libft.h"
#include "push_swap.h"

static void	count_ops(t_ops ops, size_t *counts)
{
	size_t	i;

	i = -1;
	while (++i < ops.len)
		counts[ops.buf[i]]++;
}

static void	print_row(size_t *counts, size_t start, size_t end)
{
	static const char	*names[OP_COUNT] = {"sa", "sb", "ss", "pa", "pb", "ra",
			"rb", "rr", "rra", "rrb", "rrr"};
	size_t				i;

	printferr("[bench] ");
	i = start;
	while (i < end)
	{
		if (i > start)
			printferr("  ");
		printferr("%s:  %u", names[i], (unsigned int)counts[i]);
		i++;
	}
	printferr("\n");
}

static void	print_disorder(unsigned int disorder)
{
	printferr("[bench] disorder: %u.", disorder / 100);
	if (disorder % 100 < 10)
		printferr("%d", 0);
	printferr("%u%%\n", disorder % 100);
}

static void	its_a_strategy(t_data *d, const t_algo *algo)
{
	static const char	*classes[3] = {"O(n²)", "O(n√n)", "O(n log n)"};

	if (d->strategy == F_ADAPT)
		printferr("[bench] strategy: Adaptive / ");
	else
		printferr("[bench] strategy: %s / ", algo->name);
	printferr("%s\n", classes[algo->complexity]);
}

void	print_bench(t_data *d, const t_algo *algo)
{
	size_t	counts[OP_COUNT];

	ft_bzero(counts, sizeof(counts));
	count_ops(d->ops, counts);
	print_disorder(d->disorder);
	its_a_strategy(d, algo);
	printferr("[bench] total_ops: %u\n", (unsigned int)d->ops.len);
	print_row(counts, 0, 5);
	print_row(counts, 5, OP_COUNT);
}
