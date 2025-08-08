/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipeline_tokenizer.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iaktas <iaktas@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/01 00:00:00 by iaktas            #+#    #+#             */
/*   Updated: 2025/08/01 00:00:00 by iaktas           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

static int	count_pipes(t_token *tokens)
{
	int		count;
	t_token	*current;

	count = 0;
	current = tokens;
	while (current)
	{
		if (current->type == TOKEN_PIPE)
			count++;
		current = current->next;
	}
	return (count);
}

static t_token	*copy_token(t_token *original)
{
	t_token	*new_token;

	new_token = create_token(original->content, original->type);
	return (new_token);
}

static void	add_token_to_segment(t_token **segment_head, t_token *token_to_add)
{
	t_token	*current;
	t_token	*new_token;

	new_token = copy_token(token_to_add);
	if (!new_token)
		return;

	if (!*segment_head)
	{
		*segment_head = new_token;
		return;
	}

	current = *segment_head;
	while (current->next)
		current = current->next;
	
	current->next = new_token;
	new_token->prev = current;
}

t_pipeline	*split_by_pipes(t_token *tokens)
{
	t_pipeline	*pipeline;
	t_token		*current;
	int			pipe_count;
	int			segment_index;

	if (!tokens)
		return (NULL);

	pipe_count = count_pipes(tokens);
	
	pipeline = malloc(sizeof(t_pipeline));
	if (!pipeline)
		return (NULL);

	pipeline->count = pipe_count + 1;  // Number of commands = pipes + 1
	pipeline->token_lists = malloc(sizeof(t_token *) * pipeline->count);
	if (!pipeline->token_lists)
	{
		free(pipeline);
		return (NULL);
	}

	// Initialize all token lists to NULL
	int i;
	for (i = 0; i < pipeline->count; i++)
		pipeline->token_lists[i] = NULL;

	current = tokens;
	segment_index = 0;

	while (current && segment_index < pipeline->count)
	{
		if (current->type == TOKEN_PIPE)
		{
			// Move to next segment
			segment_index++;
		}
		else
		{
			// Add token to current segment
			add_token_to_segment(&pipeline->token_lists[segment_index], current);
		}
		current = current->next;
	}

	return (pipeline);
}

void	free_pipeline(t_pipeline *pipeline)
{
	int	i;

	if (!pipeline)
		return;

	if (pipeline->token_lists)
	{
		for (i = 0; i < pipeline->count; i++)
		{
			if (pipeline->token_lists[i])
				free_tokens(pipeline->token_lists[i]);
		}
		free(pipeline->token_lists);
	}
	free(pipeline);
}

void	print_pipeline_structure(t_pipeline *pipeline)
{
	int	i;

	if (!pipeline)
	{
		printf("❌ Pipeline is NULL\n");
		return;
	}

	printf("\n🔗 PIPELINE STRUCTURE ANALYSIS:\n");
	printf("═══════════════════════════════════════════════════════════════\n");
	printf("📊 Total pipe operators found: %d\n", pipeline->count - 1);
	printf("📊 Total command segments: %d\n", pipeline->count);
	printf("═══════════════════════════════════════════════════════════════\n");

	for (i = 0; i < pipeline->count; i++)
	{
		printf("\n🏷️  TOKEN LIST [%d]:\n", i);
		printf("─────────────────────────────────────────────────────────────\n");
		
		if (pipeline->token_lists[i])
		{
			t_token *current = pipeline->token_lists[i];
			int token_count = 0;
			
			printf("┌─────┬─────────────────┬────────────────────────────────────────┐\n");
			printf("│ No. │ Type            │ Content                                │\n");
			printf("├─────┼─────────────────┼────────────────────────────────────────┤\n");
			
			while (current)
			{
				char *type_str;
				char content_display[37];
				
				// Get type string
				if (current->type == TOKEN_NONE)
					type_str = "NONE";
				else if (current->type == TOKEN_REDIRECT_IN)
					type_str = "RED_L";
				else if (current->type == TOKEN_REDIRECT_OUT)
					type_str = "REDIRECT_OUT";
				else if (current->type == TOKEN_APPEND)
					type_str = "APPEND";
				else if (current->type == TOKEN_HEREDOC)
					type_str = "HEREDOC";
				else
					type_str = "OTHER";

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

				printf("│ %-3d │ %-15s │ %-38s │\n", token_count + 1, type_str, content_display);
				current = current->next;
				token_count++;
			}
			
			printf("└─────┴─────────────────┴────────────────────────────────────────┘\n");
			printf("📊 Tokens in this segment: %d\n", token_count);
		}
		else
		{
			printf("⚠️  This segment is empty (NULL)\n");
		}
	}
	
	printf("\n═══════════════════════════════════════════════════════════════\n");
	printf("✅ Pipeline analysis completed!\n");
}
