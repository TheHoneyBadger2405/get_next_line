/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dmadeira <dmadeira@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 19:50:57 by dmadeira          #+#    #+#             */
/*   Updated: 2026/12/02 19:52:27 by dmadeira         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

int	ft_strlen(char *str)
{
	int	i;

	i = 0;
	while (str[i])
		i++;
	return (i);
}

char	*ft_strdup(char *s)
{
	size_t	size;
	size_t	i;
	char	*dup;

	size = 0;
	while (s[size])
		size++;
	dup = malloc((size + 1) * sizeof(char));
	if (!dup)
		return (NULL);
	i = 0;
	while (i < size)
	{
		dup[i] = s[i];
		i++;
	}
	dup[i] = '\0';
	return (dup);
}

char	*add_line(char *base, char *add, int add_size)
{
	int		i;
	int		base_size;
	char	*new;

	i = 0;
	base_size = ft_strlen(base);
	new = malloc(base_size + add_size + 1);
	if (!new)
	{
		free(base);
		return (NULL);
	}
	while (i < base_size + add_size)
	{
		if (i < base_size)
			new[i] = base[i];
		else
			new[i] = add[i - base_size];
		i++;
	}
	new[i] = '\0';
	free(base);
	return (new);
}

int	line_len(t_stash *stash)
{
	int		i;
	char	*start;

	i = 0;
	start = stash->content + stash->index;
	while (i < stash->bytes_read - stash->index && start[i] != '\n')
		i++;
	if (i < stash->bytes_read - stash->index)
		return (i + 1);
	return (i);
}

char	*get_line(char *base, t_stash *stash, int fd)
{
	if (stash->index >= stash->bytes_read)
	{
		stash->bytes_read = read(fd, stash->content, BUFFER_SIZE);
		stash->index = 0;
	}
	if (stash->bytes_read > 0)
	{
		base = add_line(base, stash->content + stash->index, line_len(stash));
		if (!base)
			return (NULL);
		stash->index += line_len(stash);
		if (base[ft_strlen(base) - 1] != '\n')
			return (get_line(base, stash, fd));
	}
	if (ft_strlen(base) > 0 && stash->bytes_read != -1)
		return (base);
	free(base);
	return (NULL);
}
