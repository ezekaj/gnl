/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils_bonus.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elzekaj <elzekaj@student.42.fr>            #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025-11-10 10:55:59 by elzekaj           #+#    #+#             */
/*   Updated: 2025-11-10 10:55:59 by elzekaj          ###   ########elzekaj@  */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

int	ft_strlen(char *str)
{
	int	i;

	if (!str)
		return (0);
	i = 0;
	while (str[i])
		i++;
	return (i);
}

char	*ft_strchr(char *str, int c)
{
	size_t	i;

	i = 0;
	if (!str)
		return (NULL);
	while (str[i])
	{
		if (str[i] == (char) c)
			return ((char *)(str + i));
		i++;
	}
	if ((char)c == '\0')
		return ((char *)(str + i));
	return (NULL);
}

size_t	ft_strlcpy(char	*dst, char *src, size_t size)
{
	size_t	i;

	i = 0;
	if (size == 0)
		return (ft_strlen(src));
	while (i < size - 1 && src[i])
	{
		dst[i] = src[i];
		i++;
	}
	dst[i] = '\0';
	return (ft_strlen(src));
}

char	*ft_strjoin(char **buffer, char *line)
{
	size_t	i;
	size_t	j;
	char	*ns;

	i = -1;
	j = -1;
	if (!*buffer)
	{
		*buffer = malloc(1);
		(*buffer)[0] = 0;
	}
	ns = malloc(ft_strlen(line) + ft_strlen(*buffer) + 1);
	if (!ns)
		return (NULL);
	while ((*buffer)[++i])
		ns[i] = (*buffer)[i];
	while (line[++j])
		ns[i + j] = line[j];
	ns[i + j] = 0;
	free(*buffer);
	*buffer = ns;
	return (*buffer);
}
