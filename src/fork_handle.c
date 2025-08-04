/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fork_handle.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lmiguel- <lmiguel-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/16 15:04:09 by lmiguel-          #+#    #+#             */
/*   Updated: 2024/04/16 18:02:31 by lmiguel-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

void	fork_handle(char **argv, t_pipe *t_pipe, char **envp)
{
	pid_t	pid;

	pid = fork();
	if (pid == 0)
		child1_process_functions(argv, t_pipe, envp);
}
