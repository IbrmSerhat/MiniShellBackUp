/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iaktas <iaktas@student.42istanbul.com.t    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/15 00:00:00 by iaktas            #+#    #+#             */
/*   Updated: 2025/08/01 13:09:55 by iaktas           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

int	g_signal_flag = 0;

static void	signal_handler(int sig)
{
	if (sig == SIGINT)
	{
		g_signal_flag = SIGINT;
		write(STDOUT_FILENO, "\n", 1);
		rl_on_new_line();
		rl_replace_line("", 0);
		rl_redisplay();
	}
	else if (sig == SIGQUIT)
	{
		g_signal_flag = SIGQUIT;
	}
}

static void	setup_signals(void)
{
	signal(SIGINT, signal_handler);
	signal(SIGQUIT, SIG_IGN);
}

void	shell_loop(t_shell *shell)
{
	char		*input;
	t_token		*tokens;
	t_command	*cmd_list;

	while (1)
	{
		input = readline(PROMPT);
		if (!input)
		{
			printf("exit\n");
			break ;
		}
		if (*input)
		{
			add_history(input);
			tokens = advanced_lexer(input);  // Use advanced lexer
			if (tokens)
			{
				improved_expand_tokens(tokens, shell->environment);  // Use improved expander
				remove_quotes_from_tokens(tokens);  // Remove quotes FIRST
				post_expansion_tokenize(&tokens);  // Then re-tokenize
				cmd_list = parser(tokens);
				if (cmd_list)
					print_parsed_input(tokens, cmd_list);
				free_commands(cmd_list);
				free_tokens(tokens);
			}
		}
		free(input);
	}
}

int	main(int argc, char **argv, char **envp)
{
	t_shell	shell;

	(void)argc;
	(void)argv;
	shell.environment = copy_env(envp);
	shell.exit_status = 0;
	setup_signals();
	shell_loop(&shell);
	free_env_list(shell.environment);
	return (shell.exit_status);
}
