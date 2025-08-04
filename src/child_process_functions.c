/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   child_process_functions.c                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lmiguel- <lmiguel-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/15 17:34:05 by lmiguel-          #+#    #+#             */
/*   Updated: 2024/04/16 15:27:13 by lmiguel-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

void	child1_process_functions(char **argv, t_pipe *t_pipe, char **envp)
{
	if (t_pipe->here_doc == 1)
		here_doc_process_handle1(t_pipe, argv[3], envp);
	child1_proccess_handle(t_pipe, argv[t_pipe->current_com + 2], envp);
}

void	child2_process_functions(char **argv, t_pipe *t_pipe, char **envp)
{
	if (permission_check(argv[t_pipe->com_num + 2], 1) == -1)
		error_handler_2(t_pipe, argv[t_pipe->com_num + 2]);
	if (t_pipe->here_doc == 1)
		here_doc_process_handle2(t_pipe, argv[4], envp);
	child2_proccess_handle(t_pipe, argv[t_pipe->current_com + 2], envp);
}
