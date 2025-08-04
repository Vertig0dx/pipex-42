/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lmiguel- <lmiguel-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/12 13:55:09 by lmiguel-          #+#    #+#             */
/*   Updated: 2024/04/16 17:45:00 by lmiguel-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PIPEX_H
# define PIPEX_H

# include <stdio.h>
# include <unistd.h>
# include <stdlib.h>
# include <fcntl.h>
# include <errno.h>
# include <sys/types.h>
# include <sys/wait.h>
# include "../libft/libft.h"
# include "../libft/ft_printf.h"

typedef struct s_pipe
{
	char		**coms;
	char		**paths;
	char		*true_command;
	char		*com_path;
	int			*fd_w;
	int			*fd_r;
	int			current_com;
	int			here_doc_fd_w;
	int			here_doc_fd_r;
	int			com_num;
	int			infile_fd;
	int			outfile_fd;
	int			is_command;
	int			here_doc;
	int			valid_envp;
}			t_pipe;

//char and char*
//static char	*access_check(t_pipe *pipe, char *true_command);

//int and unsigned int
int		alloc_pipes(t_pipe *t_pipe);
void	close_all_fds(void);
int		close_fds(t_pipe *p);
int		close_fds2(t_pipe *t_pipe);
int		here_doc_checker(char *argv1, char *limiter, t_pipe *t_pipe);
int		here_doc_open_fds(t_pipe *t_pipe, char *outfile);
int		open_fds(t_pipe *p, char *infile, char *outfile);
int		permission_check(char *file, int type);

//void
void	all_free(t_pipe *t_pipe);
void	arg_split(t_pipe *t_pipe, char **envp, char *argv);
void	child_handle(t_pipe *t_pipe, char *argv);
void	child1_process_functions(char **argv, 
			t_pipe *t_pipe, char **envp);
void	child2_process_functions(char **argv,
			t_pipe *t_pipe, char **envp);
void	child1_proccess_handle(t_pipe *t_pipe, char *argv, char **envp);
void	child2_proccess_handle(t_pipe *t_pipe, char *argv, char **envp);
void	close_all_fds(void);
void	error_handler_1(t_pipe *t_pipe);
void	error_handler_2(t_pipe *t_pipe, char *file);
void	exit_all(t_pipe *t_pipe);
void	fork_handle(char **argv, t_pipe *t_pipe, char **envp);
void	here_doc_process_handle1(t_pipe *t_pipe,
			char *argv, char **envp);
void	here_doc_process_handle2(t_pipe *t_pipe, 
			char *argv, char **envp);

#endif