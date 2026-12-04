/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   leaf_ops.c                                       :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: spuschma <spuschma@student.42vienna.com>  #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/12/01 16:30:35 by spuschma         #+#    #+#              */
/*   Updated: 2026/12/01 18:48:48 by spuschma        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "leaf.h"

int	ls_off(const t_lstate *s, int list)
{
	int	sum;
	int	i;

	sum = 0;
	i = -1;
	while (++i < list)
		sum += s->len[i];
	return (sum);
}

static void	ls_move(t_lstate *s, int from, int to)
{
	char	tmp;
	int		t;
	int		i;

	i = ls_off(s, from);
	tmp = s->e[i];
	s->len[from]--;
	s->len[to]++;
	t = ls_off(s, to);
	while (i < t)
	{
		s->e[i] = s->e[i + 1];
		i++;
	}
	while (i > t)
	{
		s->e[i] = s->e[i - 1];
		i--;
	}
	s->e[t] = tmp;
}

static void	ls_swap(t_lstate *s, int list)
{
	int		i;
	char	tmp;

	i = ls_off(s, list);
	tmp = s->e[i];
	s->e[i] = s->e[i + 1];
	s->e[i + 1] = tmp;
}

static const t_atom	*ls_atoms(t_op op)
{
	static const t_atom	table[OP_COUNT][2] = {
	{{ATOM_SWAP, L_A_TOP, L_A_TOP}, {ATOM_NONE, L_A_TOP, L_A_TOP}},
	{{ATOM_SWAP, L_B_TOP, L_B_TOP}, {ATOM_NONE, L_A_TOP, L_A_TOP}},
	{{ATOM_SWAP, L_A_TOP, L_A_TOP}, {ATOM_SWAP, L_B_TOP, L_B_TOP}},
	{{ATOM_MOVE, L_B_TOP, L_A_TOP}, {ATOM_NONE, L_A_TOP, L_A_TOP}},
	{{ATOM_MOVE, L_A_TOP, L_B_TOP}, {ATOM_NONE, L_A_TOP, L_A_TOP}},
	{{ATOM_MOVE, L_A_TOP, L_A_BOT}, {ATOM_NONE, L_A_TOP, L_A_TOP}},
	{{ATOM_MOVE, L_B_TOP, L_B_BOT}, {ATOM_NONE, L_A_TOP, L_A_TOP}},
	{{ATOM_MOVE, L_A_TOP, L_A_BOT}, {ATOM_MOVE, L_B_TOP, L_B_BOT}},
	{{ATOM_MOVE, L_A_BOT, L_A_TOP}, {ATOM_NONE, L_A_TOP, L_A_TOP}},
	{{ATOM_MOVE, L_B_BOT, L_B_TOP}, {ATOM_NONE, L_A_TOP, L_A_TOP}},
	{{ATOM_MOVE, L_A_BOT, L_A_TOP}, {ATOM_MOVE, L_B_BOT, L_B_TOP}},
	};

	return (table[op]);
}

int	ls_apply(t_lstate *s, t_op op)
{
	const t_atom	*atoms = ls_atoms(op);
	int				i;

	i = -1;
	while (++i < 2)
	{
		if (atoms[i].kind == ATOM_SWAP)
			if (s->len[atoms[i].from] < 2)
				return (0);
		if (atoms[i].kind == ATOM_MOVE)
			if (s->len[atoms[i].from] < 1)
				return (0);
	}
	i = -1;
	while (++i < 2)
	{
		if (atoms[i].kind == ATOM_SWAP)
			ls_swap(s, atoms[i].from);
		if (atoms[i].kind == ATOM_MOVE)
			ls_move(s, atoms[i].from, atoms[i].to);
	}
	return (1);
}
