/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   get_next_line_bonus.h                             :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: spuschma <spuschma@student.42vienna.com>  #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/10/12 10:57:43 by spuschma         #+#    #+#              */
/*   Updated: 2026/12/08 14:37:59 by spuschma        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_BONUS_H
# define GET_NEXT_LINE_BONUS_H

# include <unistd.h>
# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 42
# endif
# ifndef T_LINE_DEFINED
#  define T_LINE_DEFINED

typedef struct s_line
{
	char	*str;
	size_t	end;
	size_t	size;
	ssize_t	nl;
}			t_line;

# endif

char		*get_next_line(int fd);

#endif
