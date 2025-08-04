/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   here_doc_checker.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lmiguel- <lmiguel-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/11 15:13:39 by lmiguel-          #+#    #+#             */
/*   Updated: 2024/04/17 14:25:31 by lmiguel-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

int	here_doc_open_pipe(t_pipe *t_pipe)
{
	int		here_doc_fd[2];

	if (pipe(here_doc_fd) < 0)
	{
		perror("");
		exit(2);
	}
	t_pipe->here_doc_fd_w = here_doc_fd[1];
	t_pipe->here_doc_fd_r = here_doc_fd[0];
	return (0);
}

int	here_doc_checker(char *argv1, char *limiter, t_pipe *t_pipe)
{
	char	*inputs;

	if (strcmp(argv1, "here_doc") == 0)
	{
		t_pipe->here_doc = 1;
		here_doc_open_pipe(t_pipe);
		while (1)
		{
			inputs = get_next_line(STDIN_FILENO);
			if (ft_strncmp(inputs, limiter, (ft_strlen(limiter))) == 0)
				break ;
			else
			{
				ft_putstr_fd(inputs, t_pipe->here_doc_fd_w);
				free(inputs);
			}
		}
		close(t_pipe->here_doc_fd_w);
		free(inputs);
		t_pipe->com_num--;
		return (0);
	}
	else
		return (-1);
}

int	here_doc_open_fds(t_pipe *t_pipe, char *outfile)
{
	t_pipe->outfile_fd = open(outfile, O_RDWR | O_CREAT | O_APPEND, 0644);
	if (permission_check(outfile, 1) == -1)
	{
		ft_putstr_fd("No such file or directory: ", 2);
		ft_putendl_fd(outfile, 2);
		return (0);
	}
	if (t_pipe->outfile_fd == -1)
	{
		ft_putstr_fd("No such file or directory: ", 2);
		ft_putendl_fd(outfile, 2);
		return (0);
	}
	return (1);
}
