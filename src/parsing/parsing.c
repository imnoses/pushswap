/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   parsing.c                                         :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: spuschma <spuschma@student.42vienna.com>  #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/10/28 17:06:36 by spuschma         #+#    #+#              */
/*   Updated: 2026/12/07 17:53:57 by spuschma        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include "push_swap.h"
#include <stddef.h>
#include <stdlib.h>

static t_data	*init_stacks(int *numbers, int n)
{
	t_data	*d;

	d = ft_calloc(1, sizeof(t_data));
	if (!d)
		exit((ft_putendl_fd("Error", 2), free(numbers), 1));
	d->initial_arr = numbers;
	d->n = n;
	d->a.size = n;
	d->a.cap = n;
	d->b.cap = n;
	d->disorder = compute_disorder(numbers, n);
	d->a.arr = malloc(n * sizeof(int));
	d->b.arr = malloc(n * sizeof(int));
	exit_if(!d->a.arr || !d->b.arr || d->a.size < 1, d);
	ft_memcpy(d->a.arr, numbers, n * sizeof(int));
	return (d);
}

static size_t	count_dooku(int n, char **list)
{
	size_t	result;
	int		arg;
	size_t	i;

	result = 0;
	arg = -1;
	while (++arg < n)
	{
		i = -1;
		while (list[arg][++i])
		{
			if (!ft_isws(list[arg][i]) && (!list[arg][i + 1]
					|| ft_isws(list[arg][i + 1])))
				result++;
		}
	}
	return (result);
}

static ssize_t	fill_array(int argc, char **argv, int *nums)
{
	int		err;
	int		i;
	size_t	j;
	size_t	k;
	char	**num_strs;

	err = 0;
	i = 0;
	j = 0;
	while (i < argc)
	{
		num_strs = splitws(argv[i++]);
		if (!num_strs)
			return (-1);
		k = -1;
		while (num_strs[++k])
		{
			err |= !status_atoi(num_strs[k], nums + j++);
			free(num_strs[k]);
		}
		free(num_strs);
	}
	if (err)
		return (-1);
	return (j);
}

static void	pars_flags(int argc, char **argv, t_data *d)
{
	int		i;
	char	set[3];

	ft_bzero(set, sizeof(set));
	i = 0;
	while (++i < argc && argv[i][0] == '-' && argv[i][1] == '-')
	{
		if (ft_strcmp(argv[i], "--bench") == 0)
			d->is_bench = ++set[0];
		else if (ft_strcmp(argv[i], "--adaptive") == 0)
			d->strategy = F_ADAPT * ++set[1];
		else if (ft_strcmp(argv[i], "--simple") == 0)
			d->strategy = F_SIMPL * ++set[1];
		else if (ft_strcmp(argv[i], "--medium") == 0)
			d->strategy = F_MEDIU * ++set[1];
		else if (ft_strcmp(argv[i], "--complex") == 0)
			d->strategy = F_COMPL * ++set[1];
		else if (ft_strcmp(argv[i], "--count-only") == 0)
			d->is_count_only = ++set[2];
		else
			set[0] = 2;
	}
	if (set[0] > 1 || set[1] > 1 || set[2] > 1)
		exit((ft_putendl_fd("Error", 2), free_data(d), 0));
}

t_data	*pars_args(int argc, char **argv)
{
	int		offset;
	int		*nums;
	ssize_t	size;
	t_data	*data;

	offset = 0;
	while (++offset < argc && argv[offset][0] == '-' && argv[offset][1] == '-')
		;
	size = count_dooku(argc - offset, argv + offset);
	nums = malloc(size * sizeof(int));
	if (!nums && size > 0)
		exit((ft_putendl_fd("Error", 2), 1));
	size = fill_array(argc - offset, argv + offset, nums);
	if (size == 0)
		exit((free(nums), 0));
	if (size < 0 || !index_array(nums, size))
		exit((ft_putendl_fd("Error", 2), free(nums), 1));
	data = init_stacks(nums, size);
	pars_flags(argc, argv, data);
	return (data);
}
