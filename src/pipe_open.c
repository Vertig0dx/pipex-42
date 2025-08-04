/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipe_open.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lmiguel- <lmiguel-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/16 13:47:20 by lmiguel-          #+#    #+#             */
/*   Updated: 2024/04/16 17:20:42 by lmiguel-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

int	alloc_pipes(t_pipe *t_pipe)
{
	int	n;
	int	*fd;

	n = 0;
	fd = malloc(sizeof(int) * 2);
	if (fd == 0)
		return (free(fd), -1);
	t_pipe->fd_w = malloc(sizeof(int) * (t_pipe->com_num - 1));
	if (t_pipe->fd_w == 0)
		return (free(t_pipe->fd_w), -1);
	t_pipe->fd_r = malloc(sizeof(int) * (t_pipe->com_num - 1));
	if (t_pipe->fd_r == 0)
		return (free(t_pipe->fd_r), -1);
	while (n < (t_pipe->com_num - 1))
	{
		if ((pipe(fd)) < 0)
			return (-1);
		t_pipe->fd_w[n] = fd[1];
		t_pipe->fd_r[n] = fd[0];
		n++;
	}
	free(fd);
	return (0);
}
