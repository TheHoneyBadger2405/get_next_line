/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dmadeira <dmadeira@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 19:52:17 by dmadeira          #+#    #+#             */
/*   Updated: 2026/12/02 19:52:18 by dmadeira         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 42
# endif

# define MAX_FD 1024

# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>
# include <stdio.h>
# include <fcntl.h>

typedef struct s_stash
{
	char	content[BUFFER_SIZE];
	int		index;
	int		bytes_read;
}	t_stash;

char	*get_next_line(int fd);

int		ft_strlen(char *str);
char	*ft_strdup(char *s);
char	*add_line(char *base, char *add, int add_size);
int		line_len(t_stash *stash);
char	*get_line(char *base, t_stash *stash, int fd);

#endif
