/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   here_doc_process_handle.c                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lmiguel- <lmiguel-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/15 15:24:31 by lmiguel-          #+#    #+#             */
/*   Updated: 2024/04/17 14:54:24 by lmiguel-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

void	here_doc_process_handle1(t_pipe *t_pipe, 
		char *argv, char **envp)
{
	t_pipe->current_com++;
	if (dup2(t_pipe->fd_w[t_pipe->current_com], STDOUT_FILENO) == -1 || 
		dup2(t_pipe->here_doc_fd_r, STDIN_FILENO) == -1)
	{
		close_all_fds();
		all_free(t_pipe);
		exit(EXIT_FAILURE);
	}
	arg_split(t_pipe, envp, argv);
	child_handle(t_pipe, argv);
	close_all_fds();
	if (t_pipe->com_path == NULL || (access(t_pipe->com_path, F_OK)) == -1)
		error_handler_1(t_pipe);
	if ((t_pipe->com_path == NULL && t_pipe->is_command == 0) || 
		execve(t_pipe->com_path, t_pipe->coms, envp) == -1)
	{
		all_free(t_pipe);
		perror("pipex");
		close_all_fds();
		exit(EXIT_FAILURE);
	}
}

void	here_doc_process_handle2(t_pipe *t_pipe,
		char *argv, char **envp)
{
	if ((dup2(t_pipe->fd_r[t_pipe->current_com], STDIN_FILENO) == -1) || 
		(dup2(t_pipe->outfile_fd, STDOUT_FILENO) == -1))
	{
		close_all_fds();
		all_free(t_pipe);
		exit(EXIT_FAILURE);
	}
	arg_split(t_pipe, envp, argv);
	child_handle(t_pipe, argv);
	close_all_fds();
	if (t_pipe->com_path == NULL || (access(t_pipe->com_path, F_OK)) == -1)
		error_handler_1(t_pipe);
	if ((execve(t_pipe->com_path, t_pipe->coms, envp) == -1)
		|| (t_pipe->com_path == NULL && t_pipe->is_command == 0))
	{
		all_free(t_pipe);
		perror("pipex");
		close_all_fds();
		exit(EXIT_FAILURE);
	}
}
