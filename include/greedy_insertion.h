/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   greedy_insertion.h                                :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: paziehen <paziehen@student.42vienna.com>  #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/11/28 16:59:26 by paziehen         #+#    #+#              */
/*   Updated: 2026/11/30 17:13:00 by paziehen        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#ifndef GREEDY_INSERTION_H
# define GREEDY_INSERTION_H

# include "push_swap.h"

int	greedy_insertion(t_data *d);
int	position_of_max(t_stack *s);
int	target_in_b(t_stack *s, int value);

#endif
