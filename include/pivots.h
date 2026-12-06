/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   pivots.h                                          :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: spuschma <spuschma@student.42vienna.com>  #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/11/28 21:23:40 by spuschma         #+#    #+#              */
/*   Updated: 2026/12/06 22:38:18 by spuschma        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#ifndef PIVOTS_H
# define PIVOTS_H

# include "locations.h"
# include <stddef.h>

typedef struct s_split
{
	size_t		n_low;
	size_t		n_mid;
}				t_split;

typedef struct s_dp_cell
{
	size_t		cost;
	t_split		split;
	size_t		pair_cost;
	t_split		pair_split;
}				t_dp_cell;

typedef struct s_dp_table
{
	t_dp_cell	*cells;
	size_t		n;
}				t_dp_table;

int				build_dp_table(t_dp_table *t);

t_dp_cell		*get_cell(t_dp_table *t, t_location loc, size_t size);

t_split			get_dp_split(t_dp_table *t, t_location loc, size_t size);

void			free_dp_table(t_dp_table *t);

#endif
