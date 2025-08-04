/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   open_fds.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lmiguel- <lmiguel-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/27 14:47:14 by lmiguel-          #+#    #+#             */
/*   Updated: 2024/04/24 14:29:02 by lmiguel-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

int	close_fds(t_pipe *p)
{
	if (p->fd_w[p->current_com] != STDIN_FILENO 
		&& p->fd_w[p->current_com] != STDOUT_FILENO
		&& p->fd_w[p->current_com] != STDERR_FILENO 
		&& p->fd_w[p->current_com] != -1)
		close(p->fd_w[p->current_com]);
	if (p->fd_r[p->current_com] != STDIN_FILENO 
		&& p->fd_r[p->current_com] != STDOUT_FILENO
		&& p->fd_r[p->current_com] != STDERR_FILENO 
		&& p->fd_r[p->current_com] != -1)
		close(p->fd_r[p->current_com]);
	if (p->infile_fd != STDIN_FILENO && p->infile_fd != STDOUT_FILENO 
		&& p->infile_fd != STDERR_FILENO && p->infile_fd != -1)
		close(p->infile_fd);
	if (p->outfile_fd != STDIN_FILENO && p->outfile_fd != STDOUT_FILENO 
		&& p->outfile_fd != STDERR_FILENO && p->outfile_fd != -1)
		close(p->outfile_fd);
	if (p->here_doc_fd_r != STDIN_FILENO && p->here_doc_fd_r != STDOUT_FILENO 
		&& p->here_doc_fd_r != STDERR_FILENO && p->here_doc_fd_r != -1)
		close(p->here_doc_fd_r);
	if (p->here_doc_fd_w != STDIN_FILENO && p->here_doc_fd_w != STDOUT_FILENO 
		&& p->here_doc_fd_w != STDERR_FILENO && p->here_doc_fd_w != -1)
		close(p->here_doc_fd_w);
	return (0);
}

void	close_all_fds(void)
{
	int	i;

	i = 3;
	while (i < FOPEN_MAX)
	{
		close(i);
		i++;
	}
} 

int	close_fds2(t_pipe *t_pipe)
{
	int	i;

	i = 0;
	while (i < t_pipe->com_num - 1)
	{
		if (t_pipe->fd_w[i] != STDIN_FILENO 
			&& t_pipe->fd_w[i] != STDOUT_FILENO
			&& t_pipe->fd_w[i] != STDERR_FILENO 
			&& t_pipe->fd_w[i] != -1)
			close(t_pipe->fd_w[i]);
		if (t_pipe->fd_r[i] != STDIN_FILENO 
			&& t_pipe->fd_r[i] != STDOUT_FILENO
			&& t_pipe->fd_r[i] != STDERR_FILENO 
			&& t_pipe->fd_r[i] != -1)
			close(t_pipe->fd_r[i]);
		i++;
	}
	return (0);
}

int	permission_check(char *file, int type)
{
	if (type == 0)
	{
		if ((access(file, R_OK) == -1) && (access(file, F_OK) == 0))
		{
			ft_putstr_fd("permission denied: ", 2);
			ft_putendl_fd(file, 2);
			return (-1);
		}
	}
	else
	{
		if ((access(file, W_OK) == -1) && (access(file, F_OK) == 0))
			return (-1);
	}
	return (0);
}

int	open_fds(t_pipe *p, char *infile, char *outfile)
{
	p->infile_fd = open(infile, O_RDWR);
	p->outfile_fd = open(outfile, O_RDWR | O_CREAT | O_TRUNC, 0644);
	if (permission_check(infile, 0) == -1)
		return (0);
	if (permission_check(outfile, 1) == -1)
		return (0);
	if (p->infile_fd == -1)
	{
		ft_putstr_fd("No such file or directory: ", 2);
		ft_putendl_fd(infile, 2);
		return (0);
	}
	if (p->outfile_fd == -1)
	{
		ft_putstr_fd("No such file or directory: ", 2);
		ft_putendl_fd(outfile, 2);
		return (0);
	}
	return (1);
}
