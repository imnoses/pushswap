/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   dp_table.c                                        :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: spuschma <spuschma@student.42vienna.com>  #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/11/29 12:44:24 by spuschma         #+#    #+#              */
/*   Updated: 2026/11/29 12:45:17 by spuschma        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "chunks.h"
#include "locations.h"
#include "pivots.h"
#include <stddef.h>
#include <stdlib.h>

t_dp_cell	*get_cell(t_dp_table *t, t_location loc, size_t size)
{
	return (&t->cells[(loc * (t->n + 1)) + size]);
}

t_split	get_dp_split(t_dp_table *t, t_location loc, size_t size)
{
	return (get_cell(t, loc, size)->split);
}

void	free_dp_table(t_dp_table *t)
{
	free(t->cells);
}
