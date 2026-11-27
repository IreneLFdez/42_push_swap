/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helemart <helemart@student.42madrid.c      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/16 12:38:12 by helemart          #+#    #+#             */
/*   Updated: 2026/10/16 12:38:48 by helemart         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*ft_strjoin_gnl(const char *s1, const char *s2)
{
	char	*str;
	size_t	i;
	size_t	j;

	i = 0;
	j = 0;
	if (!s1 || !s2)
		return (NULL);
	if ((size_t)search(s1, '\0') > (size_t) - (size_t)search(s2, '\0') - 1)
		return (NULL);
	str = ft_calloc_gnl((search(s1, '\0') + search(s2, '\0') + 1));
	if (str == NULL)
		return (NULL);
	while (s1 && s1[i])
	{
		str[i] = s1[i];
		i++;
	}
	while (s2 && s2[j])
	{
		str[i + j] = s2[j];
		j++;
	}
	str[i + j] = '\0';
	return (str);
}

char	*ft_strdup_gnl(const char *s)
{
	int		i;
	char	*str_dup;

	if (!s)
		return (NULL);
	str_dup = ft_calloc_gnl(search(s, '\0') + 1);
	if (str_dup == NULL)
		return (NULL);
	i = 0;
	while (s[i])
	{
		str_dup[i] = s[i];
		i++;
	}
	str_dup[i] = '\0';
	return (str_dup);
}

int	search(const char *s, int c)
{
	int	i;

	i = 0;
	if (!s)
		return (-1);
	while (s[i])
	{
		if (s[i] == (char)c)
			return (i);
		i++;
	}
	if (s[i] == (char)c)
		return (i);
	return (-1);
}

char	*ft_substr_gnl(const char *s, unsigned int start, size_t len)
{
	size_t	i;
	size_t	length;
	char	*substr;

	if (!s)
		return (NULL);
	length = search(s, '\0');
	if (start >= length)
		return (ft_strdup_gnl(""));
	if (len > length - start)
		len = length - start;
	substr = ft_calloc_gnl(len + 1);
	if (substr == NULL)
		return (NULL);
	i = 0;
	while (i < len)
	{
		substr[i] = s[start + i];
		i++;
	}
	substr[i] = '\0';
	return (substr);
}

void	*ft_calloc_gnl(size_t total_bytes)
{
	size_t	i;
	char	*pointer;

	if (total_bytes == 0)
		return (malloc(0));
	if (total_bytes > (size_t) - 1)
		return (NULL);
	pointer = malloc(total_bytes);
	if (!pointer)
		return (NULL);
	i = 0;
	while (i < total_bytes)
	{
		pointer[i] = 0;
		i++;
	}
	return (pointer);
}
