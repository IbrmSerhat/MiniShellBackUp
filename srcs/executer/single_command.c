/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   single_command.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iaktas <iaktas@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/21 19:58:14 by iaktas            #+#    #+#             */
/*   Updated: 2025/08/21 19:58:15 by iaktas           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

void	execute_single_command(t_shell *shell, t_command *cmd)
{
	if (!shell || !cmd || !cmd->cmd)
		return ;
	if (is_builtin_command(cmd->cmd))
		execute_builtin(shell, cmd);
	else
		execute_external(shell, cmd);
}
