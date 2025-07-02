/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nashena <nashena@student.42heilbronn.de    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/25 14:10:54 by nashena           #+#    #+#             */
/*   Updated: 2025/03/31 12:39:11 by nashena          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_H
# define FT_PRINTF_H
# include <stdarg.h>
# include <stdlib.h>
# include <unistd.h>

int				ft_parsetype(const char c, va_list amount);
int				ft_printf(const char *str, ...);
int				ft_print_id(int num);
int				ft_putchar(int c);
int				ft_putstr(char *s);
int				ft_puthex(unsigned int num, const char *str);
int				ft_putptr(void *pnum);
int				ft_printptr(uintptr_t pnum);
unsigned int	ft_putunsign(unsigned int num);

#endif