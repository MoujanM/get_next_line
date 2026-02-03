/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.h                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mmirdama <mmirdama@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/29 19:28:48 by mmirdama          #+#    #+#             */
/*   Updated: 2025/12/29 19:29:31 by mmirdama         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_BONUS_H
# define GET_NEXT_LINE_BONUS_H

# include <stdlib.h>
# include <unistd.h>
# include <fcntl.h> 

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 42

# endif

typedef struct s_fdnode
{
	int				fd;
	char			*stash;
	struct s_fdnode	*next;
}	t_fdnode;

char		*get_next_line(int fd);
t_fdnode	*get_fd_node(t_fdnode **registry, int fd);
char		*read_to_stash(int fd, char *stash);
char		*extract_line(char *stash);
char		*update_stash(char *stash);

char		*ft_strchr(const char *s, int c);
char		*ft_strdup(const char *s);
void		remove_node(t_fdnode **registry, int fd);
char		*ft_free_join(char *stash, char *buffer);
size_t		ft_strlen(const char *str);

#endif