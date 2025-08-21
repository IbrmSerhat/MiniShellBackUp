/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cmd_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iaktas <iaktas@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/21 20:00:27 by iaktas            #+#    #+#             */
/*   Updated: 2025/08/21 20:00:29 by iaktas           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../includes/minishell.h"

int	is_heredoc_delimeter(t_token *token)
{
	t_token	*prev;

	prev = token->prev;
	if (prev && prev->type == TOKEN_HEREDOC)
		return (TRUE);
	return (FALSE);
}

int	cleanup_and_return_error(t_shell *shell)
{
	if (shell->commands)
		free_command_list(shell->commands);
	shell->commands = NULL;
	return (FALSE);
}

int	argument_counter(t_token *token_list)
{
	t_token	*curr;
	int		arg_count;

	arg_count = 0;
	curr = token_list;
	while (curr)
	{
		if (curr->type == TOKEN_COMMAND || curr->type == TOKEN_ARGUMENT)
			arg_count++;
		curr = curr->next;
	}
	return (arg_count);
}
