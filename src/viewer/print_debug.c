/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print_debug.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iaktas <iaktas@student.42istanbul.com.t    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/13 11:51:34 by iaktas            #+#    #+#             */
/*   Updated: 2025/08/13 11:52:03 by iaktas           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static char	*get_token_type_name(t_token_types type)
{
	if (type == TOKEN_NONE)
		return ("NONE");
	else if (type == TOKEN_WORD)
		return ("WORD");
	else if (type == TOKEN_COMMAND)
		return ("COMMAND");
	else if (type == TOKEN_ARGUMENT)
		return ("ARGUMENT");
	else if (type == TOKEN_FILE)
		return ("FILE");
	else if (type == TOKEN_PIPE)
		return ("PIPE");
	else if (type == TOKEN_REDIRECT_IN)
		return ("RED_L");
	else if (type == TOKEN_REDIRECT_OUT)
		return ("REDIRECT_OUT");
	else if (type == TOKEN_APPEND)
		return ("APPEND");
	else if (type == TOKEN_HEREDOC)
		return ("HEREDOC");
	return ("UNKNOWN");
}

void	print_tokens(t_token *tokens)
{
	t_token	*current;
	int		i;

	if (!tokens)
	{
		printf("🔍 LEXER OUTPUT: No tokens found\n");
		return ;
	}
	printf("\n🔍 LEXER OUTPUT - TOKENS:\n");
	printf("┌─────┬─────────────────┬────────────────────────┐\n");
	printf("│ No. │ Type            │ Content                │\n");
	printf("├─────┼─────────────────┼────────────────────────┤\n");
	current = tokens;
	i = 1;
	while (current)
	{
		printf("│ %-3d │ %-15s │ %-22s │\n", i, 
			get_token_type_name(current->type), current->content);
		current = current->next;
		i++;
	}
	printf("└─────┴─────────────────┴────────────────────────┘\n");
}

void	print_commands(t_command *cmd_list)
{
	t_command	*current;
	int			cmd_num;
	int			i;

	if (!cmd_list)
	{
		printf("🔧 PARSER OUTPUT: No commands found\n");
		return ;
	}
	printf("\n🔧 PARSER OUTPUT - COMMANDS:\n");
	current = cmd_list;
	cmd_num = 1;
	while (current)
	{
		printf("┌─────────────────────────────────────────────────┐\n");
		printf("│ Command #%-2d                                  │\n", cmd_num);
		printf("├─────────────────────────────────────────────────┤\n");
		if (current->arguments)
		{
			printf("│ Arguments:                                      │\n");
			i = 0;
			while (current->arguments[i])
			{
				printf("│   [%d]: %-36s │\n", i, current->arguments[i]);
				i++;
			}
		}
		else
		{
			printf("│ Arguments: (none)                               │\n");
		}
		if (current->input_file)
			printf("│ Input file: %-32s │\n", current->input_file);
		if (current->output_file)
		{
			printf("│ Output file: %-31s │\n", current->output_file);
			if (current->append_mode)
				printf("│ Append mode: YES                                │\n");
		}
		printf("└─────────────────────────────────────────────────┘\n");
		current = current->next;
		cmd_num++;
		if (current)
			printf("                       ↓ PIPE ↓\n");
	}
}

void	print_parsed_input(t_token *tokens, t_command *cmd_list)
{
	printf("\n" "═══════════════════════════════════════════════════════════════\n");
	printf("                    📋 PARSE RESULTS                    \n");
	printf("═══════════════════════════════════════════════════════════════\n");
	print_tokens(tokens);
	print_commands(cmd_list);
	printf("═══════════════════════════════════════════════════════════════\n\n");
}
