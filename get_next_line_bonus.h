/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.h                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jurdiale <jurdiale@student.42malaga.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/07 09:44:23 by jurdiale          #+#    #+#             */
/*   Updated: 2026/05/07 11:54:04 by jurdiale         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_BONUS_H
# define GET_NEXT_LINE_BONUS_H

# include <stdlib.h>
# include <unistd.h>

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 42
# endif

# define MAX_FD 1024

char	*get_next_line(int fd);

int		ft_strlen_bonus_gnl(char *s);
char	*ft_strchr_bonus_gnl(char *s, int c);
char	*handle_read_error_bonus(char **remainder, char *buffer);
char	*ft_strdup_bonus_gnl(char *s);
char	*ft_strjoin_bonus_gnl(char *s1, char *s2);

#endif
