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

char	*ft_get_line(char **buffer)
{
	char	*line;
	char	*nl_pos;
	int		i;

	line = NULL;
	nl_pos = NULL;
	i = 0;
	if (!*buffer)
		return (NULL);
	nl_pos = ft_strchr(*buffer, '\n');
	if (nl_pos)
		i = nl_pos - *buffer + 1;
	else
		i = ft_strlen(*buffer);
	line = malloc(i + 1);
	if (!line)
		return (NULL);
	ft_strlcpy(line, *buffer, i + 1);
	ft_strlcpy(*buffer, *buffer + i, ft_strlen(*buffer) - i + 1);
	if (**buffer == 0)
	{
		free(*buffer);
		*buffer = NULL;
	}
	return (line);
}

void	create_line(char **buffer, int fd)
{
	char	*line;
	int		ch_read;

	while (!ft_strchr(*buffer, '\n'))
	{
		line = malloc(BUFFER_SIZE + 1);
		if (!line)
			return ;
		ch_read = read(fd, line, BUFFER_SIZE);
		if (ch_read <= 0)
		{
			free(line);
			return ;
		}
		line[ch_read] = '\0';
		ft_strjoin(buffer, line);
		free (line);
	}
}

char	*get_next_line(int fd)
{
	static char		*buffer;
	char			*line;

	line = NULL;
	if (fd < 0 || BUFFER_SIZE <= 0 || read(fd, line, 0) < 0)
		return (free(buffer), buffer = NULL, NULL);
	create_line(&buffer, fd);
	if (buffer == NULL)
		return (NULL);
	line = ft_get_line(&buffer);
	if (!line)
	{
		free(buffer);
		buffer = NULL;
		return (NULL);
	}
	return (line);
}

// int	main(void)
// {
// 	int		fd;
// 	char	*line;

// 	fd = open("file.txt", O_RDONLY);
// 	if (fd < 0)
// 	{
// 		if (fd < 0)
// 		{
// 			perror("Failed to open file");
// 			return (1);
// 		}
// 	}
// 	while (line != NULL)
// 	{
// 		line = get_next_line(fd);
// 		printf("%s", line);
// 		free(line);
// 	}
// 	close(fd);
// 	return (0);
// }
