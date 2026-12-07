/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   mergepass.c                                       :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: spuschma <spuschma@student.42vienna.com>  #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/12/07 10:24:11 by spuschma         #+#    #+#              */
/*   Updated: 2026/12/07 14:09:03 by spuschma        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include "optimization.h"
#include "push_swap.h"
#include <stddef.h>
#include <stdlib.h>

static int	kind(unsigned char op)
{
	if (op == RA || op == RB)
		return (0);
	if (op == RRA || op == RRB)
		return (1);
	if (op == SA || op == SB)
		return (2);
	return (-1);
}

static size_t	copy_rest(unsigned char *out, unsigned char *ops, size_t len,
		size_t *p)
{
	size_t	i;

	i = 0;
	while (*p < len && ops[*p] != PA && ops[*p] != PB)
		out[i++] = ops[(*p)++];
	return (i);
}

static size_t	zip_segment(unsigned char *out, unsigned char *l[2],
		size_t lens[2], size_t p[2])
{
	size_t						i;
	static const unsigned char	fused[3] = {RR, RRR, SS};

	i = 0;
	while (p[0] < lens[0] && l[0][p[0]] != PA && l[0][p[0]] != PB
		&& p[1] < lens[1] && l[1][p[1]] != PA && l[1][p[1]] != PB)
	{
		if (kind(l[0][p[0]]) != kind(l[1][p[1]]))
			out[i++] = l[0][p[0]];
		else
		{
			out[i++] = fused[kind(l[0][p[0]])];
			p[1]++;
		}
		p[0]++;
	}
	i += copy_rest(out + i, l[0], lens[0], &p[0]);
	i += copy_rest(out + i, l[1], lens[1], &p[1]);
	return (i);
}

static size_t	zip_all(unsigned char *out, unsigned char *l[2], size_t lens[2])
{
	size_t	p[2];
	size_t	len;

	p[0] = 0;
	p[1] = 0;
	len = 0;
	while (p[0] < lens[0] || p[1] < lens[1])
	{
		len += zip_segment(out + len, l, lens, p);
		if (p[0] < lens[0])
		{
			out[len++] = l[0][p[0]];
			p[0]++;
			p[1]++;
		}
	}
	return (len);
}

int	optimize_ops_list(t_ops *ops)
{
	unsigned char	*a_b_ops[2];
	unsigned char	*out;
	size_t			a_b_len[2];
	size_t			len;

	if (ops->len < 2)
		return (1);
	a_b_ops[0] = ft_calloc(ops->len, sizeof(unsigned char));
	a_b_ops[1] = ft_calloc(ops->len, sizeof(unsigned char));
	out = malloc(2 * ops->len * sizeof(unsigned char));
	if (!a_b_ops[0] || !a_b_ops[1] || !out)
		return (free(a_b_ops[0]), free(a_b_ops[1]), free(out), 0);
	split_ops(ops, a_b_ops, a_b_len);
	cancel_opposites(a_b_ops[0], &a_b_len[0], 0);
	cancel_opposites(a_b_ops[1], &a_b_len[1], 0);
	len = zip_all(out, a_b_ops, a_b_len);
	cancel_opposites(out, &len, 1);
	if (len < ops->len)
	{
		ft_memcpy(ops->buf, out, len);
		ops->len = len;
	}
	return (free(a_b_ops[0]), free(a_b_ops[1]), free(out), 1);
}
