/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   _bonus.c                                          :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: spuschma <spuschma@student.42vienna.com>  #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/12/08 13:27:32 by spuschma         #+#    #+#              */
/*   Updated: 2026/12/08 16:38:13 by spuschma        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"
#include "libft.h"
#include "push_swap.h"
#include <stdlib.h>

static int	parse_op(t_data *d, char *op_str)
{
	if (ft_strcmp(op_str, "sa\n") == 0)
		return (record(d, SA), 1);
	if (ft_strcmp(op_str, "sb\n") == 0)
		return (record(d, SB), 1);
	if (ft_strcmp(op_str, "ss\n") == 0)
		return (record(d, SS), 1);
	if (ft_strcmp(op_str, "pa\n") == 0)
		return (record(d, PA), 1);
	if (ft_strcmp(op_str, "pb\n") == 0)
		return (record(d, PB), 1);
	if (ft_strcmp(op_str, "ra\n") == 0)
		return (record(d, RA), 1);
	if (ft_strcmp(op_str, "rb\n") == 0)
		return (record(d, RB), 1);
	if (ft_strcmp(op_str, "rr\n") == 0)
		return (record(d, RR), 1);
	if (ft_strcmp(op_str, "rra\n") == 0)
		return (record(d, RRA), 1);
	if (ft_strcmp(op_str, "rrb\n") == 0)
		return (record(d, RRB), 1);
	if (ft_strcmp(op_str, "rrr\n") == 0)
		return (record(d, RRR), 1);
	return (0);
}

int	main(int argc, char **argv)
{
	t_data	*d;
	char	*op;

	if (argc > 1 && argv[1][0] && argv[1][1] == '-')
		exit((ft_putendl_fd("Error", 2), 1));
	d = pars_args(argc, argv);
	op = get_next_line(0);
	while (op && op[0] != '\n')
	{
		if (!parse_op(d, op))
		{
			get_next_line(-1);
			free(op);
			free_data(d);
			exit((ft_putendl_fd("Error", 2), 1));
		}
		free(op);
		op = get_next_line(0);
	}
	(get_next_line(-1), free(op));
	if (verify(d))
		ft_putendl_fd("OK", 1);
	else
		ft_putendl_fd("KO", 1);
	free_data(d);
}
