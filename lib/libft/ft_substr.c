/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_substr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nashena <nashena@student.42heilbronn.de    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/18 09:51:59 by nashena           #+#    #+#             */
/*   Updated: 2025/03/19 13:50:56 by nashena          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_substr(char const *s, unsigned int start, size_t len)
{
	char	*sub_str;
	size_t	str_lenght;

	if (s == NULL)
		return (NULL);
	str_lenght = ft_strlen(s);
	if ((size_t)start >= str_lenght)
		return (ft_strdup (""));
	if (len > str_lenght - (size_t)start)
		len = str_lenght -(size_t)start;
	sub_str = (char *)malloc(len + 1);
	if (sub_str == NULL)
		return (NULL);
	ft_memcpy(sub_str, s, len);
	*(sub_str + len) = '\0';
	return (sub_str);
}
