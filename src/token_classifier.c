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
			token->type == TOKEN_APPEND ||
			token->type == TOKEN_HEREDOC);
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
		if (is_redirect_token(current))
		{
			// This is a redirect operator, next token should be FILE
			if (current->next && current->next->type == TOKEN_NONE)
			{
				current->next->type = TOKEN_FILE;
				current = current->next; // Move to FILE token
			}
		}
		else if (current->type == TOKEN_NONE)
		{
			// Regular token - CMD if first, otherwise ARG
			if (!cmd_assigned)
			{
				current->type = TOKEN_COMMAND;
				cmd_assigned = 1;
			}
			else
				current->type = TOKEN_ARGUMENT;
		}
		// If current is already a classified token, don't change it
		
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

void	print_classified_pipeline(t_pipeline *pipeline)
{
	int	i;

	if (!pipeline)
	{
		printf("❌ Pipeline is NULL\n");
		return;
	}

	printf("\n🏆 FINAL CLASSIFICATION ANALYSIS:\n");
	printf("═══════════════════════════════════════════════════════════════\n");
	printf("📊 Pipeline with %d command segments\n", pipeline->count);
	printf("═══════════════════════════════════════════════════════════════\n");

	for (i = 0; i < pipeline->count; i++)
	{
		printf("\n🏷️  [%d] KONUMU - TOKEN CLASSIFICATION:\n", i);
		printf("─────────────────────────────────────────────────────────────\n");
		
		if (pipeline->token_lists[i])
		{
			t_token *current = pipeline->token_lists[i];
			
			printf("┌─────┬─────────────────┬────────────────────────────────────────┐\n");
			printf("│ No. │ Classification  │ Content                                │\n");
			printf("├─────┼─────────────────┼────────────────────────────────────────┤\n");
			
			int token_num = 1;
			while (current)
			{
				char *class_str;
				char content_display[37];
				
				// Get classification string
				if (current->type == TOKEN_COMMAND)
					class_str = "CMD";
				else if (current->type == TOKEN_ARGUMENT)
					class_str = "ARG";
				else if (current->type == TOKEN_FILE)
					class_str = "FILE";
				else if (current->type == TOKEN_REDIRECT_IN)
					class_str = "RED_L";
				else if (current->type == TOKEN_REDIRECT_OUT)
					class_str = "REDIRECT_OUT";
				else if (current->type == TOKEN_APPEND)
					class_str = "APPEND";
				else if (current->type == TOKEN_HEREDOC)
					class_str = "HEREDOC";
				else if (current->type == TOKEN_NONE)
					class_str = "NONE";
				else
					class_str = "OTHER";

				// Prepare content display
				if (!current->content || current->content[0] == '\0')
					snprintf(content_display, 37, "<empty>");
				else if (strlen(current->content) > 35)
				{
					strncpy(content_display, current->content, 32);
					content_display[32] = '.';
					content_display[33] = '.';
					content_display[34] = '.';
					content_display[35] = '\0';
				}
				else
					strncpy(content_display, current->content, 36);

				printf("│ %-3d │ %-15s │ %-38s │\n", token_num, class_str, content_display);
				current = current->next;
				token_num++;
			}
			
			printf("└─────┴─────────────────┴────────────────────────────────────────┘\n");
		}
		else
		{
			printf("⚠️  This position is empty (NULL)\n");
		}
	}
	
	printf("\n═══════════════════════════════════════════════════════════════\n");
	printf("✅ Final classification completed!\n");
}
