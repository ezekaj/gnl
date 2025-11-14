/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elzekaj <elzekaj@student.42.fr>            #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025-11-10 09:56:21 by elzekaj           #+#    #+#             */
/*   Updated: 2025-11-10 09:56:21 by elzekaj          ###   ########elzekaj@  */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static char	*append_chunk(char *stash, char *chunk, ssize_t bytes)
{
	char	*joined;

	chunk[bytes] = '\0';
	joined = ft_strjoin(stash, chunk);
	if (!joined)
	{
		free(chunk);
		free(stash);
		return (NULL);
	}
	free(chunk);
	free(stash);
	return (joined);
}

static char	*read_until_newline(int fd, char *stash)
{
	char	*chunk;
	ssize_t	bytes;

	while (!stash || !ft_strchr(stash, '\n'))
	{
		chunk = malloc(BUFFER_SIZE + 1);
		if (!chunk)
			return (free(stash), NULL);
		bytes = read(fd, chunk, BUFFER_SIZE);
		if (bytes <= 0)
		{
			free(chunk);
			if (bytes < 0)
				return (free(stash), NULL);
			break ;
		}
		stash = append_chunk(stash, chunk, bytes);
		if (!stash)
			return (NULL);
	}
	return (stash);
}

static char	*extract_line(char *stash)
{
	char	*line;
	char	*nl;
	size_t	len;

	if (!stash || *stash == '\0')
		return (NULL);
	nl = ft_strchr(stash, '\n');
	if (nl)
		len = (size_t)(nl - stash) + 1;
	else
		len = ft_strlen(stash);
	line = malloc(len + 1);
	if (!line)
		return (NULL);
	ft_strlcpy(line, stash, len + 1);
	return (line);
}

static char	*trim_stash(char *stash)
{
	char	*nl;
	char	*rest;
	size_t	len;

	nl = ft_strchr(stash, '\n');
	if (!nl)
	{
		free(stash);
		return (NULL);
	}
	len = ft_strlen(nl + 1);
	rest = malloc(len + 1);
	if (!rest)
	{
		free(stash);
		return (NULL);
	}
	ft_strlcpy(rest, nl + 1, len + 1);
	free(stash);
	return (rest);
}

char	*get_next_line(int fd)
{
	static char	*stash;
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	stash = read_until_newline(fd, stash);
	if (!stash)
		return (NULL);
	if (stash[0] == '\0')
	{
		free(stash);
		stash = NULL;
		return (NULL);
	}
	line = extract_line(stash);
	if (!line)
		return (free(stash), stash = NULL, NULL);
	stash = trim_stash(stash);
	return (line);
}
