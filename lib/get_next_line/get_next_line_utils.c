/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nashena <nashena@student.42heilbronn.de    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/03 15:01:26 by nashena           #+#    #+#             */
/*   Updated: 2025/04/25 15:09:54 by nashena          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

size_t	ft_strlen(const char *s)
{
	size_t	len;

	if (!s)
		return (0);
	len = 0;
	while (s[len])
		len++;
	return (len);
}

char	*ft_strchr(const char *s, int c)
{
	if (!s)
		return (NULL);
	while (*s)
	{
		if (*s == (char)c)
			return ((char *)s);
		s++;
	}
	if ((char)c == '\0')
		return ((char *)s);
	return (NULL);
}

void	*ft_memcpy(void *dst, const void *src, size_t n)
{
	size_t	i;

	if (!dst && !src)
		return (NULL);
	i = 0;
	while (i < n)
	{
		((unsigned char *)dst)[i] = ((unsigned char *)src)[i];
		i++;
	}
	return (dst);
}

char	*ft_strjoin(char const *temp_storage, char const *buffer)
{
	size_t	stash_len;
	size_t	buffer_len;
	char	*result;

	if (!buffer && !temp_storage)
		return (NULL);
	stash_len = ft_strlen(temp_storage);
	buffer_len = ft_strlen(buffer);
	result = (char *)malloc(stash_len + buffer_len + 1);
	if (!result)
		return (NULL);
	if (temp_storage)
		ft_memcpy(result, temp_storage, stash_len);
	ft_memcpy(result + stash_len, buffer, buffer_len + 1);
	return (result);
}
