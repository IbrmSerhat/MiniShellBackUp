/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipeline_child.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iaktas <iaktas@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/21 20:04:30 by iaktas            #+#    #+#             */
/*   Updated: 2025/08/21 20:04:31 by iaktas           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../includes/minishell.h"

void	execute_pipeline_child(t_shell *shell, t_command *cmd)
{
	if (!cmd || !cmd->cmd)
		exit(127);
	if (is_builtin_command(cmd->cmd))
	{
		execute_builtin(shell, cmd);
		exit(shell->exit_status);
	}
	else
		execute_external_in_pipeline(shell, cmd);
}
