/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   greedy_insertion.h                                :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: paziehen <paziehen@student.42vienna.com>  #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/11/28 16:59:26 by paziehen         #+#    #+#              */
/*   Updated: 2026/12/05 22:19:27 by paziehen        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#ifndef GREEDY_INSERTION_H
# define GREEDY_INSERTION_H

# include "push_swap.h"

typedef struct s_cost
{
	int	idx;
	int	cost_a;
	int	cost_b;
	int	cost_total;
}		t_cost;

t_cost	get_cheapest(t_data *d);
t_cost	get_cost(t_data *d, int idx);
int		greedy_execute(t_data *d, t_cost cheapest);
int		greedy_insertion(t_data *d);
int		position_of_max(t_stack *s);
int		position_of_min(t_stack *s);
int		sort_small(t_data *d);
int		target_in_a(t_stack *s, int value);
int		target_in_b(t_stack *s, int value);

#endif
