/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils_bonus.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mmirdama <mmirdama@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/29 19:30:09 by mmirdama          #+#    #+#             */
/*   Updated: 2026/01/02 15:55:32 by mmirdama         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

char	*ft_strchr(const char *s, int c)
{
	char	*ptr;

	if (!s)
		return (NULL);
	ptr = (char *)s;
	while (*ptr != c)
	{
		if (*ptr == '\0')
			return (NULL);
		ptr++;
	}
	return (ptr);
}

char	*ft_strdup(const char *s)
{
	char	*ptr;
	int		i;
	int		s_len;

	s_len = ft_strlen(s);
	ptr = malloc((s_len + 1) * sizeof(char));
	if (!ptr)
		return (NULL);
	i = 0;
	while (i < s_len)
	{
		ptr[i] = s[i];
		i++;
	}
	ptr[i] = '\0';
	return (ptr);
}

size_t	ft_strlen(const char *str)
{
	size_t	len;

	if (!str)
		return (0);
	len = 0;
	while (*str != '\0')
	{
		len++;
		str++;
	}
	return (len);
}

void	remove_node(t_fdnode **registry, int fd)
{
	t_fdnode	*previous;
	t_fdnode	*current;

	if (!registry || !*registry)
		return ;
	current = *registry;
	previous = NULL;
	while (current)
	{
		if (current->fd == fd)
		{
			if (!previous)
				*registry = current->next;
			else
				previous->next = current->next;
			free(current->stash);
			free(current);
			return ;
		}
		previous = current;
		current = current->next;
	}
}

char	*ft_free_join(char *stash, char *buffer)
{
	size_t		j;
	size_t		i;
	char		*new_stash;
	size_t		stash_len;
	size_t		buffer_len;

	stash_len = ft_strlen(stash);
	buffer_len = ft_strlen(buffer);
	new_stash = malloc(stash_len + buffer_len + 1);
	if (!new_stash)
		return (free(stash), NULL);
	i = 0;
	while (i < stash_len)
	{
		new_stash[i] = stash[i];
		i++;
	}
	j = 0;
	while (buffer[j])
		new_stash[i++] = buffer[j++];
	new_stash[i] = '\0';
	free(stash);
	return (new_stash);
}
