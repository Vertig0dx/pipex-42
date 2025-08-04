/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lmiguel- <lmiguel-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/12 14:35:12 by lmiguel-          #+#    #+#             */
/*   Updated: 2024/08/27 15:30:10 by lmiguel-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

static char	*access_check(t_pipe *pipe, char *true_command)
{
	int		i;
	char	*com_path;

	i = 0;
	if (!pipe->paths)
		return (NULL);
	while (pipe->paths[i] != NULL)
	{
		com_path = ft_strjoin(pipe->paths[i], true_command);
		if (access(com_path, F_OK) == -1)
		{
			free(com_path);
			com_path = NULL;
			i++;
		}
		else
			break ;
	}
	if (!com_path)
		com_path = ft_strdup("Invalid path");
	return (com_path);
}

void	child_handle(t_pipe *t_pipe, char *argv)
{
	if (t_pipe->is_command == 1)
	{
		t_pipe->coms = malloc(sizeof(char *) * 2);
		t_pipe->coms[0] = ft_strdup(ft_strrchr(argv, '/'));
		t_pipe->coms[1] = NULL;
		t_pipe->com_path = ft_strdup(argv);
	}
	else
	{
		t_pipe->coms = ft_split(argv, ' ');
		t_pipe->true_command = ft_strjoin("/", t_pipe->coms[0]);
		t_pipe->com_path = access_check(t_pipe, t_pipe->true_command);
	}
}

void	child1_proccess_handle(t_pipe *t_pipe, char *argv, char **envp)
{
	if (t_pipe->current_com == 0)
	{
		if (dup2(t_pipe->fd_w[t_pipe->current_com], STDOUT_FILENO) == -1 || 
			dup2(t_pipe->infile_fd, STDIN_FILENO) == -1)
			exit_all(t_pipe);
	}
	else
	{
		if (dup2(t_pipe->fd_w[t_pipe->current_com], STDOUT_FILENO) == -1 || 
			dup2(t_pipe->fd_r[t_pipe->current_com - 1], STDIN_FILENO) == -1)
			exit_all(t_pipe);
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

void	child2_proccess_handle(t_pipe *t_pipe, char *argv, char **envp)
{
	if ((dup2(t_pipe->fd_r[t_pipe->current_com - 1], STDIN_FILENO) == -1) || 
		(dup2(t_pipe->outfile_fd, STDOUT_FILENO) == -1))
		exit_all(t_pipe);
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

int	main(int argc, char **argv, char **envp)
{
	static t_pipe	t_pipe;
	pid_t			pid;

	if (argc < 5)
		return (0);
	t_pipe.com_num = argc - 3;
	t_pipe.current_com = -1;
	if (alloc_pipes(&t_pipe) == -1)
		exit_all(&t_pipe);
	if ((here_doc_checker(argv[1], argv[2], &t_pipe)) == -1)
		open_fds(&t_pipe, argv[1], argv[argc - 1]);
	else if (here_doc_open_fds(&t_pipe, argv[argc - 1]) == 0)
		exit_all(&t_pipe);
	while (++t_pipe.current_com < (t_pipe.com_num - 1))
		fork_handle(argv, &t_pipe, envp);
	pid = fork();
	if (pid == 0)
		child2_process_functions(argv, &t_pipe, envp);
	close_all_fds();
	all_free(&t_pipe);
	waitpid(pid, NULL, 0);
}
