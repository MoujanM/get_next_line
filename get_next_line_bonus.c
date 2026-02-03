/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mmirdama <mmirdama@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/29 19:28:40 by mmirdama          #+#    #+#             */
/*   Updated: 2026/01/02 15:53:52 by mmirdama         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

char	*get_next_line(int fd)
{
	static t_fdnode	*registry = NULL;
	t_fdnode		*node;
	char			*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	node = get_fd_node(&registry, fd);
	if (!node)
		return (NULL);
	node->stash = read_to_stash(fd, node->stash);
	if (!node->stash)
		return (remove_node(&registry, fd), NULL);
	line = extract_line(node->stash);
	if (!line)
		return (remove_node(&registry, fd), NULL);
	node->stash = update_stash(node->stash);
	if (!node->stash)
		remove_node(&registry, fd);
	return (line);
}

t_fdnode	*get_fd_node(t_fdnode **registry, int fd)
{
	t_fdnode	*current;
	t_fdnode	*new_fdnode;

	current = *registry;
	while (current)
	{
		if (current->fd == fd)
			return (current);
		current = current->next;
	}
	new_fdnode = malloc(sizeof(t_fdnode));
	if (!new_fdnode)
		return (NULL);
	new_fdnode->fd = fd;
	new_fdnode->stash = NULL;
	new_fdnode->next = *registry;
	*registry = new_fdnode;
	return (new_fdnode);
}

char	*read_to_stash(int fd, char *stash)
{
	int		chars_read;
	char	*buffer;

	chars_read = 0;
	buffer = malloc(BUFFER_SIZE + 1);
	if (!buffer)
		return (free(stash), (stash = NULL), NULL);
	while (!stash || !ft_strchr(stash, '\n'))
	{
		chars_read = read(fd, buffer, BUFFER_SIZE);
		if (chars_read <= 0)
			break ;
		buffer[chars_read] = '\0';
		stash = ft_free_join(stash, buffer);
		if (!stash)
			break ;
	}
	free(buffer);
	if (chars_read == -1)
	{
		free(stash);
		return (NULL);
	}
	return (stash);
}

char	*extract_line(char *stash)
{
	char	*line;
	int		i;
	int		j;

	if (!stash || !*stash)
		return (free(stash), NULL);
	i = 0;
	while (stash[i] && stash[i] != '\n')
		i++;
	line = malloc((i + (stash[i] == '\n') + 1) * sizeof(char));
	if (!line)
		return (NULL);
	j = 0;
	while (j < i)
	{
		line[j] = stash[j];
		j++;
	}
	if (stash[j] == '\n')
		line[j++] = '\n';
	line[j] = '\0';
	return (line);
}

char	*update_stash(char *stash)
{
	int		i;
	char	*new_stash;

	if (!stash)
		return (free(stash), NULL);
	i = 0;
	while (stash[i] && stash[i] != '\n')
		i++;
	if (!stash[i] || !stash[i + 1])
	{
		free(stash);
		return ((stash = NULL), NULL);
	}
	new_stash = ft_strdup(stash + i + 1);
	free(stash);
	return (new_stash);
}
