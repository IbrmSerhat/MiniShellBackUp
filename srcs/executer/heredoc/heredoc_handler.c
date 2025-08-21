/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc_handler.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iaktas <iaktas@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/21 19:58:35 by iaktas            #+#    #+#             */
/*   Updated: 2025/08/21 19:58:35 by iaktas           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../includes/minishell.h"

int	setup_heredoc_fds(t_command *cmd)
{
	int		pipe_fds[2];
	pid_t	pid;

	if (!cmd || cmd->heredoc_count == 0)
		return (TRUE);
	if (pipe(pipe_fds) == -1)
	{
		perror("pipe");
		return (FALSE);
	}
	pid = fork();
	if (pid == -1)
		return (handle_fork_error(pipe_fds));
	if (pid == 0)
		execute_heredoc_child(cmd, pipe_fds);
	else
		execute_heredoc_parent(cmd, pipe_fds, pid);
	return (TRUE);
}
