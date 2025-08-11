/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   token_classifier.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iaktas <iaktas@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/01 00:00:00 by iaktas            #+#    #+#             */
/*   Updated: 2025/08/01 00:00:00 by iaktas           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

static int	is_redirect_token(t_token *token)
{
	if (!token)
		return (0);
	return (token->type == TOKEN_REDIRECT_IN || 
			token->type == TOKEN_REDIRECT_OUT ||
			token->type == TOKEN_APPEND);
}

int contains_char(const char* str, char c) {
    while (*str != '\0') {
        if (*str == c) {
            return 1; 
        }
        str++;
    }
    return 0;
}

static void	classify_tokens_in_segment(t_token *segment_head)
{
	t_token	*current;
	int		cmd_assigned;

	if (!segment_head)
		return;
	current = segment_head;
	cmd_assigned = 0;
	while (current)
	{
		if (current->next && current->type == TOKEN_HEREDOC && current->next->type == TOKEN_NONE)
		{
			if(contains_char(current->next->content, '\'') || contains_char(current->next->content, '\"'))
			{
				current->next->type = TOKEN_EOF_QUOTE;
				current = current->next;
			}
			else 
			{
				current->next->type = TOKEN_EOF;
				current = current->next;
			}
		}
		else if (is_redirect_token(current))
		{
			if (current->next && current->next->type == TOKEN_NONE)
			{
				current->next->type = TOKEN_FILE;
				current = current->next;
			}
			
		}
		else if (current->type == TOKEN_NONE)
		{
			if (!cmd_assigned)
			{
				current->type = TOKEN_COMMAND;
				cmd_assigned = 1;
			}
			else
				current->type = TOKEN_ARGUMENT;
		}
		current = current->next;
	}
}

void	classify_pipeline_tokens(t_pipeline *pipeline)
{
	int	i;

	if (!pipeline || !pipeline->token_lists)
		return;

	for (i = 0; i < pipeline->count; i++)
	{
		if (pipeline->token_lists[i])
			classify_tokens_in_segment(pipeline->token_lists[i]);
	}
}

