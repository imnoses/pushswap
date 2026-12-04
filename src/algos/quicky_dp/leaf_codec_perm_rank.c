/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   leaf_codec_perm_rank.c                            :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: spuschma <spuschma@student.42vienna.com>  #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/12/04 11:33:34 by spuschma         #+#    #+#              */
/*   Updated: 2026/12/04 13:40:45 by spuschma        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

// Returns n!
// For n <= 9 it uses a lookup table
#include "leaf.h"

int	fact(int n)
{
	unsigned int				r;
	static const unsigned int	lookup[10] = {
		1, 1, 2, 6, 24, 120, 720, 5040, 40320, 362880
	};

	if (n <= 9)
		return (lookup[n]);
	r = 1;
	while (n > 1)
		r *= n--;
	return (r);
}

static int	lehmer_number(const unsigned char *e, int m, int i)
{
	int	count;
	int	j;

	count = 0;
	j = i;
	while (++j < m)
		if (e[j] < e[i])
			count++;
	return (count);
}

// Rank of the permuations of e[0...m-1]. Lemhmer digits with factorial weight
int	perm_rank(const unsigned char *e, int m)
{
	int	rank;
	int	i;

	rank = 0;
	i = -1;
	while (++i < m)
		rank += lehmer_number(e, m, i) * fact(m - 1 - i);
	return (rank);
}

static unsigned char	pool_take(unsigned char *pool, int n, int d)
{
	unsigned char	value;

	value = pool[d];
	while (++d < n)
		pool[d - 1] = pool[d];
	return (value);
}

// Get back the permuations from the rank
void	perm_unrank(int rank, int m, unsigned char *e)
{
	unsigned char	pool[K_LEAF];
	int				i;
	int				w;

	i = -1;
	while (++i < m)
		pool[i] = i;
	i = -1;
	while (++i < m)
	{
		w = fact(m - 1 - i);
		e[i] = pool_take(pool, m - i, rank / w);
		rank = rank % w;
	}
}
