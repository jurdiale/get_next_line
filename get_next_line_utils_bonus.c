/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils_bonus.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jurdiale <jurdiale@student.42malaga.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/07 09:44:23 by jurdiale          #+#    #+#             */
/*   Updated: 2026/05/07 11:39:10 by jurdiale         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "get_next_line_bonus.h"

int	ft_strlen_bonus_gnl(char *s)
{
	int	i;

	if (!s)
		return (0);
	i = 0;
	while (s[i])
		i++;
	return (i);
}

char	*ft_strchr_bonus_gnl(char *s, int c)
{
	if (!s)
		return (NULL);
	while (*s)
	{
		if (*s == (char)c)
			return (s);
		s++;
	}
	if (*s == (char)c)
		return (s);
	return (NULL);
}

char	*ft_strdup_bonus_gnl(char *s)
{
	int		i;
	char	*dest;

	dest = malloc(ft_strlen_bonus_gnl(s) + 1);
	if (!dest)
		return (NULL);
	i = 0;
	while (s[i])
	{
		dest[i] = s[i];
		i++;
	}
	dest[i] = '\0';
	return (dest);
}

char	*handle_read_error_bonus(char **remainder, char *buffer)
{
	free(buffer);
	free(*remainder);
	*remainder = NULL;
	return (NULL);
}

char	*ft_strjoin_bonus_gnl(char *s1, char *s2)
{
	char	*join;
	int		i;
	int		j;

	if (!s1)
		s1 = ft_strdup_bonus_gnl("");
	if (!s1)
		return (NULL);
	join = malloc(ft_strlen_bonus_gnl(s1) + ft_strlen_bonus_gnl(s2) + 1);
	if (!join)
		return (free(s1), NULL);
	i = -1;
	while (s1[++i])
		join[i] = s1[i];
	j = 0;
	while (s2[j])
	{
		join[i + j] = s2[j];
		j++;
	}
	join[i + j] = '\0';
	free(s1);
	return (join);
}
