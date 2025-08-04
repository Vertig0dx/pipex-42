/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error_handler.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lmiguel- <lmiguel-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/05 17:40:26 by lmiguel-          #+#    #+#             */
/*   Updated: 2024/04/16 15:57:07 by lmiguel-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

void	error_handler_1(t_pipe *t_pipe)
{
	if (t_pipe->com_path == NULL || 
		(ft_strcmp(t_pipe->com_path, "Invalid path")) == 0)
	{
		ft_putstr_fd("command not found: ", 2);
		ft_putendl_fd(t_pipe->coms[0], 2);
		all_free(t_pipe);
		exit(EXIT_FAILURE);
	}
	else if ((access(t_pipe->com_path, F_OK)) == -1)
	{
		all_free(t_pipe);
		perror("pipex");
		exit(EXIT_FAILURE);
	}
}

void	error_handler_2(t_pipe *t_pipe, char *file)
{
	close_fds(t_pipe);
	ft_putstr_fd("permission denied: ", 2);
	ft_putendl_fd(file, 2);
	exit(EXIT_FAILURE);
}
