/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   interactive_viewer.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iaktas <iaktas@student.42istanbul.com.t    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/11 14:26:19 by iaktas            #+#    #+#             */
/*   Updated: 2025/08/15 12:51:50 by iaktas           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"
#include <stdio.h>

void	print_stage_header(const char *stage_name, const char *description)
{
    printf("\x1b[31m");
    printf("\n\n\n\n\n");
	printf("┌─────────────────────────────────────────────────────────────────┐\n");
	printf("│ %s%-63s \n", stage_name, "");
	printf("│ %s%-63s \n", description, "");
	printf("└─────────────────────────────────────────────────────────────────┘\n");
    printf("\x1b[0m\n");
}

void	print_original_tokens(t_token *tokens)
{
	t_token	*current;
	int		count;

	printf("\n🔍 TOKEN STREAM:\n");
	printf("┌─────┬─────────────────┬────────────────────────────────────────┐\n");
	printf("│ No. │ Type            │ Content                                │\n");
	printf("├─────┼─────────────────┼────────────────────────────────────────┤\n");

	current = tokens;
	count = 1;
	while (current)
	{
		char *type_str;
		char content_display[37];
		
		// Get type string
		if (current->type == TOKEN_NONE)
			type_str = "NONE";
		else if (current->type == TOKEN_COMMAND)
			type_str = "CMD";
		else if (current->type == TOKEN_ARGUMENT)
			type_str = "ARG";
		else if (current->type == TOKEN_FILE)
			type_str = "FILE";
		else if (current->type == TOKEN_PIPE)
			type_str = "PIPE";
		else if (current->type == TOKEN_REDIRECT_IN)
			type_str = "RED_L";
		else if (current->type == TOKEN_REDIRECT_OUT)
			type_str = "REDIRECT_OUT";
		else if (current->type == TOKEN_APPEND)
			type_str = "APPEND";
		else if (current->type == TOKEN_HEREDOC)
			type_str = "HEREDOC";
		else if (current->type == TOKEN_EOF)
			type_str = "EOF";
		else if (current->type == TOKEN_EOF_QUOTE)
			type_str = "EOF QUOTE";
		else
			type_str = "UNKNOWN";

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

		printf("│ %-3d │ %-15s │ %-38s │\n", count, type_str, content_display);
		current = current->next;
		count++;
	}
	printf("└─────┴─────────────────┴────────────────────────────────────────┘\n");
}

void	process_and_display_input(char *input, t_env *env_list)
{
	t_token		*tokens;
	t_pipeline	*pipeline;
	int			hata;

	hata = 0;
	if (!input || !*input)
		return;

	printf("\n🚀 PROCESSING INPUT: \"%s\"\n", input);
	printf("═══════════════════════════════════════════════════════════════════\n");

	// Stage 1: Syntax Check
	print_stage_header("STAGE 2:", "Syntax Check");
	if (!syntax_check(input))
	{
		printf("HATAAA HATAAA SERHATIN HATASII");
		hata = 1;
	}

	// Stage 2: Advanced lexer
	print_stage_header("STAGE 1:", "Advanced Lexing");
	tokens = advanced_lexer(input);
	if (!tokens)
	{
		printf("❌ Lexer failed!\n");
		return;
	}
	print_original_tokens(tokens);

	// Stage 3: EOF and EOF_QUOTE
	print_stage_header("STAGE 3:", "Mark all EOF Tokens");
	mark_eof_tokens(tokens);
	print_original_tokens(tokens);


	// Stage 4: Variable expansion
	print_stage_header("STAGE 4:", "Variable Expansion");
	improved_expand_tokens(tokens, env_list);
	print_original_tokens(tokens);

	// Stage 5: Post-expansion tokenization
	print_stage_header("STAGE 5:", "Post-Expansion Tokenization");
	post_expansion_tokenize(&tokens);
	print_original_tokens(tokens);
	
	// Stage 6: Quote removal
	print_stage_header("STAGE 6:", "Quote Removal");
	remove_quotes_from_tokens(tokens);
	print_original_tokens(tokens);

	// Before Final Stage For Redirect
	print_stage_header("BEFORE FINAL:", "ReDirect Check");
	if (!check_redirects(tokens))
	{
		printf("HATTTAAA HATTAAA LAN HATTAAA");
	}

	// Pipeline Stage: Token list separation
	print_stage_header("PIPELINE STAGE:", "Token List Separation by Pipes");
	pipeline = split_by_pipes(tokens);
	if (!pipeline)
	{
		printf("❌ Pipeline tokenizer failed!\n");
		hata = 2;
		free_tokens(tokens);
		return;
	}
	print_classified_pipeline(pipeline);

	

	// Final Stage: Token classification
	print_stage_header("FINAL STAGE:", "Token Classification (CMD/ARG/FILE)");
	classify_pipeline_tokens(pipeline);
	print_classified_pipeline(pipeline);

	
	if (hata == 1)
	{
		printf("Tırnak hatasssııı \" \" ");
		printf("❌ ❌ ❌ HATAAA HATAAA SERHATIN HATASII");
	}
	else if (hata == 2)
	{
		printf("Heredoc heredoc yan yana heredoc hatasssııı \" \" ");
		printf("❌ ❌ ❌ HATAAA HATAAA SERHATIN HATASII");
	}


	// Cleanup
	free_tokens(tokens);
	free_pipeline(pipeline);
	
	printf("\n✅ Input processing completed!\n");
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
				else if (current->type == TOKEN_EOF)
					class_str = "EOF";
				else if (current->type == TOKEN_EOF_QUOTE)
					class_str = "EOF QUOTE";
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
