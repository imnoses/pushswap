/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   chunks.h                                          :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: spuschma <spuschma@student.42vienna.com>  #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/11/28 15:12:24 by spuschma         #+#    #+#              */
/*   Updated: 2026/12/06 21:16:59 by spuschma        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#ifndef CHUNKS_H
# define CHUNKS_H

# include "leaf.h"
# include "locations.h"
# include "pivots.h"
# include <stddef.h>

typedef enum e_part
{
	P_LOW,
	P_MID,
	P_HIGH,
}			t_part;

t_part		determine_part(t_chunk chunk, t_split split, int rank);

int			split_chunk(t_data *d, t_chunk c, t_split s, t_chunk out[3]);

int			sort_chunk(t_data *d, t_chunk c, t_dp_table *t,
				t_bfs bfs_array[K_LEAF]);

t_location	dest_of(t_location from, t_part part);

#endif
