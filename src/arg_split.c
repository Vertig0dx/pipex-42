/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   arg_split.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lmiguel- <lmiguel-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/12 16:01:48 by lmiguel-          #+#    #+#             */
/*   Updated: 2024/04/11 17:19:40 by lmiguel-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

static char	*hunt_path(char **arg)
{
	char	*temp;
	int		i;
	int		j;

	i = 0;
	j = 0;
	temp = NULL;
	while (arg[i] != NULL)
	{
		if (ft_strncmp(arg[i], "PATH=", 5) == 0)
		{
			temp = ft_strdup(arg[i] + 5);
			i++;
		}
		else
			i++;
	}
	return (temp);
}

int	check_arg(t_pipe *t_pipe, char *argv)
{
	if ((ft_strncmp(argv, "/", 1) == 0) && (access(argv, F_OK) == 0))
	{
		t_pipe->is_command = 1;
		return (1);
	}
	else
		t_pipe->is_command = 0;
	return (0);
}

void	arg_split(t_pipe *t_pipe, char **envp, char *argv)
{
	char	*path;
	int		valid;

	if (!argv)
		return ;
	path = NULL;
	if (!envp || !envp[0])
		t_pipe->valid_envp = -1;
	valid = check_arg(t_pipe, argv);
	if (valid == 0 && t_pipe->valid_envp == 0)
		path = hunt_path(envp);
	if ((valid == 1 && t_pipe->valid_envp == -1) 
		|| (path == NULL && valid == 0))
		return ;
	if ((t_pipe && t_pipe->is_command == 0 
			&& t_pipe->valid_envp == -1) || 
		(t_pipe->is_command == 0 && t_pipe->valid_envp == 0))
	{
		t_pipe->paths = ft_split(path, ':');
		if (path)
			free(path);
	}
}
