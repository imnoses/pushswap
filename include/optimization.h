/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   optimization.h                                    :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: spuschma <spuschma@student.42vienna.com>  #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/12/07 12:37:03 by spuschma         #+#    #+#              */
/*   Updated: 2026/12/07 13:57:05 by spuschma        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#ifndef OPTIMIZATION_H
# define OPTIMIZATION_H

# include "push_swap.h"
# include <stddef.h>

void	cancel_opposites(unsigned char *ops, size_t *len, int cancel_pushes);

void	split_ops(const t_ops *ops, unsigned char *a_b_ops[2],
			size_t a_b_len[2]);

int		optimize_ops_list(t_ops *ops);

#endif
