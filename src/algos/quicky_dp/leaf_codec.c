/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   leaf_codec.c                                      :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: spuschma <spuschma@student.42vienna.com>  #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/12/04 12:27:54 by spuschma         #+#    #+#              */
/*   Updated: 2026/12/04 13:49:28 by spuschma        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "leaf.h"

void	comp_build(t_comp *comp, int m)
{
	int	n;
	int	a;
	int	b;
	int	c;

	n = 0;
	a = -1;
	while (++a <= m)
	{
		b = -1;
		while (++b <= m - a)
		{
			c = -1;
			while (++c <= m - a - b)
			{
				comp->len[n][0] = a;
				comp->len[n][1] = b;
				comp->len[n][2] = c;
				comp->len[n][3] = m - a - b - c;
				comp->id[a][b][c] = n++;
			}
		}
	}
	comp->count = n;
	comp->m = m;
}

static int	comp_get_id(const t_comp *comp, const unsigned char *len)
{
	return (comp->id[len[0]][len[1]][len[2]]);
}

static void	comp_get_len(const t_comp *comp, int id, unsigned char *len)
{
	const unsigned char	*og;

	og = comp->len[id];
	len[0] = og[0];
	len[1] = og[1];
	len[2] = og[2];
	len[3] = og[3];
}

// goes from t_lstate to an int representing that state
int	ls_encode(const t_comp *comp, const t_lstate *s)
{
	int	perm;
	int	comp_id;

	perm = perm_rank(s->e, comp->m);
	comp_id = comp_get_id(comp, s->len);
	return (perm * comp->count + comp_id);
}

// goes from an int representation of a t_lstate to the t_lstate
void	ls_decode(const t_comp *comp, int n, t_lstate *s)
{
	perm_unrank(n / comp->count, comp->m, s->e);
	comp_get_len(comp, n % comp->count, s->len);
}
