/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jurdiale <jurdiale@student.42malaga.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/06 16:52:53 by jurdiale          #+#    #+#             */
/*   Updated: 2026/05/07 12:08:57 by jurdiale         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "get_next_line.h"

static char	*extract_line(char *remainder, char sep)
{
	char	*line;
	int		i;

	if (!remainder || !*remainder)
		return (NULL);
	i = 0;
	while (remainder[i] && remainder[i] != sep)
		i++;
	if (remainder[i] == sep)
		i++;
	line = malloc(i + 1);
	if (!line)
		return (NULL);
	i = 0;
	while (remainder[i] && remainder[i] != sep)
	{
		line[i] = remainder[i];
		i++;
	}
	if (remainder[i] == sep)
		line[i++] = sep;
	line[i] = '\0';
	return (line);
}

static char	*update_remainder(char *remainder, char sep)
{
	char	*new;
	int		i;
	int		j;

	i = 0;
	while (remainder[i] && remainder[i] != sep)
		i++;
	if (!remainder[i])
	{
		free(remainder);
		return (NULL);
	}
	i++;
	new = malloc(ft_strlen_gnl(remainder) - i + 1);
	if (!new)
		return (NULL);
	j = 0;
	while (remainder[i])
		new[j++] = remainder[i++];
	new[j] = '\0';
	free (remainder);
	return (new);
}

char	*get_next_line(int fd)
{
	static char	*remainder;
	char		*line;
	char		*buffer;
	int			bytes_read;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	buffer = malloc(BUFFER_SIZE + 1);
	if (!buffer)
		return (NULL);
	bytes_read = 1;
	while (!ft_strchr_gnl(remainder, '\n') && bytes_read > 0)
	{
		bytes_read = read(fd, buffer, BUFFER_SIZE);
		if (bytes_read < 0)
			return (handle_read_error(&remainder, buffer));
		buffer[bytes_read] = '\0';
		remainder = ft_strjoin_gnl(remainder, buffer);
	}
	free (buffer);
	line = extract_line(remainder, '\n');
	remainder = update_remainder(remainder, '\n');
	return (line);
}
