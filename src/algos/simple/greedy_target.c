/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   greedy_target.c                                   :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: paziehen <paziehen@student.42vienna.com>  #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/11/30 15:16:10 by paziehen         #+#    #+#              */
/*   Updated: 2026/12/03 16:11:41 by paziehen        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "algos.h"
#include "greedy_insertion.h"

// this one seeks the maximum value in a stack
int	position_of_max(t_stack *s)
{
	int		max;
	int		recent;
	size_t	i;
	size_t	i_max;

	if (!s->size)
		return (-1);
	max = st_at(s, 0);
	i_max = 0;
	i = 0;
	while (++i < s->size)
	{
		recent = st_at(s, i);
		if (recent > max)
		{
			max = recent;
			i_max = i;
		}
	}
	return ((int)i_max);
}

int	position_of_min(t_stack *s)
{
	int		min;
	int		recent;
	size_t	i;
	size_t	i_min;

	if (!s->size)
		return (-1);
	min = st_at(s, 0);
	i_min = 0;
	i = 0;
	while (++i < s->size)
	{
		recent = st_at(s, i);
		if (recent < min)
		{
			min = recent;
			i_min = i;
		}
	}
	return ((int)i_min);
}

// The Target in b is the highest number in the stack,that is smaller than value.
// Later on b will get rotated until target is at the top.
// Value will then be pushed onto it,so that the stack will be in descending order.
int	target_in_b(t_stack *s, int value)
{
	int		target;
	int		recent;
	size_t	i;
	int		i_target;

	if (!s->size)
		return (-1);
	target = -1;
	i_target = -1;
	i = -1;
	while (++i < s->size)
	{
		recent = st_at(s, i);
		if (recent > target && recent < value)
		{
			target = recent;
			i_target = (int)i;
		}
	}
	if (i_target < 0)
		return (position_of_max(s));
	return (i_target);
}

// The target in a is smallest number in the stack larger than value.

int	target_in_a(t_stack *s, int value)
{
	int		target;
	int		recent;
	size_t	i;
	int		i_target;

	if (!s->size)
		return (-1);
	target = -1;
	i_target = -1;
	i = -1;
	while (++i < s->size)
	{
		recent = st_at(s, i);
		if ((recent < target || target < 0) && recent > value)
		{
			target = recent;
			i_target = (int)i;
		}
	}
	if (i_target < 0)
		return (position_of_min(s));
	return (i_target);
}
