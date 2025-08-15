/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iaktas <iaktas@student.42istanbul.com.t    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/15 00:00:00 by iaktas            #+#    #+#             */
/*   Updated: 2025/08/15 12:46:31 by iaktas           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

static void	setup_signals(void)
{
	signal(SIGQUIT, SIG_IGN);
}

void	shell_loop(t_shell *shell)
{
	char		*input;
	t_token		*tokens;
	t_pipeline	*pipeline;

	while (1)
	{
		input = readline(PROMPT);
		if (*input)
		{
			tokens = advanced_lexer(input);
			mark_eof_tokens(tokens);
			improved_expand_tokens(tokens, shell->environment);
			post_expansion_tokenize(&tokens);
			remove_quotes_from_tokens(tokens);
			pipeline = split_by_pipes(tokens);
			if (!pipeline)
			{
				free_tokens(tokens);
				return ;
			}
			print_classified_pipeline(pipeline);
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
