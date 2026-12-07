/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   bench.h                                           :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: paziehen <paziehen@student.42vienna.com>  #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/12/07 16:57:04 by paziehen         #+#    #+#              */
/*   Updated: 2026/12/07 17:35:23 by paziehen        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#ifndef BENCH_H
# define BENCH_H

# include <stdarg.h>
# include <unistd.h>

int	printerr_char(unsigned char c);
int	printerr_format(va_list *ap, char identifier);
int	printerr_number(unsigned long long nbr);
int	printerr_signed_number(int nbr);
int	printerr_string(const char *s);
int	printferr(const char *format, ...);

#endif
