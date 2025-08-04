/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit_all.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lmiguel- <lmiguel-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/15 17:11:59 by lmiguel-          #+#    #+#             */
/*   Updated: 2024/04/16 16:47:52 by lmiguel-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

void	exit_all(t_pipe *t_pipe)
{
	close_fds(t_pipe);
	close_fds2(t_pipe);
	all_free(t_pipe);
	exit(EXIT_FAILURE);
}
