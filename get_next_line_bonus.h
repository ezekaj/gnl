/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.h                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elzekaj <elzekaj@student.42.fr>            #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025-11-10 10:02:37 by elzekaj           #+#    #+#             */
/*   Updated: 2025-11-10 10:02:37 by elzekaj          ###   ########elzekaj@  */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_BONUS_H
# define GET_NEXT_LINE_BONUS_H

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 42
# endif

# include <unistd.h>
# include <stdlib.h>
# include <fcntl.h>
# include <stdio.h>

char	*get_next_line(int fd);
char	*ft_get_line(char **buffer);
char	*ft_strchr(char *str, int c);
char	*ft_strjoin(char **buffer, char *line);

void	create_line(char **buffer, int fd);

int		ft_strlen(char *str);

size_t	ft_strlcpy(char *dst, char *src, size_t size);

#endif
