/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   executer.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iaktas <iaktas@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/21 19:57:37 by iaktas            #+#    #+#             */
/*   Updated: 2025/08/21 19:57:39 by iaktas           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

void	executer(t_shell *shell)
{
	if (!shell || !shell->pipeline)
		return ;
	if (shell->pipeline->count == 1)
		execute_single_command(shell, shell->commands);
	else
		execute_pipeline_commands(shell, shell->pipeline->count);
}
