/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   all_free.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lmiguel- <lmiguel-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/01 18:00:39 by lmiguel-          #+#    #+#             */
/*   Updated: 2024/04/16 16:06:33 by lmiguel-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

void	all_free(t_pipe *t_pipe)
{
	int	i;

	i = -1;
	if (t_pipe->coms)
	{
		while (t_pipe->coms[++i] != NULL)
			free(t_pipe->coms[i]);
		free(t_pipe->coms);
	}
	i = -1;
	if (t_pipe->paths)
	{
		while (t_pipe->paths[++i] != NULL)
			free(t_pipe->paths[i]);
		free(t_pipe->paths);
	}
	if (t_pipe->true_command)
		free(t_pipe->true_command);
	if (t_pipe->com_path)
		free(t_pipe->com_path);
	if (t_pipe->fd_w)
		free(t_pipe->fd_w);
	if (t_pipe->fd_r)
		free(t_pipe->fd_r);
}
