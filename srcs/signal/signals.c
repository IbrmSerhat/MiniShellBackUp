/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signals.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iaktas <iaktas@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/22 00:48:55 by iaktas            #+#    #+#             */
/*   Updated: 2025/08/22 00:52:22 by iaktas           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

void	check_and_warn(int ret, const char *msg)
{
	if (ret == -1)
		perror(msg);
}

void	sigint_received(t_shell *shell)
{
	shell->exit_status = 130;
	g_sigint_received = FALSE;
}

void	handle_sigint(int signo)
{
	if (signo == SIGINT)
	{
		g_sigint_received = 1;
		write(STDOUT_FILENO, "\n", 1);
		rl_replace_line("", 0);
		rl_on_new_line();
		rl_redisplay();
	}
}

void	setup_signal_handler(void)
{
	struct sigaction	sa_int;
	struct sigaction	sa_quit;
	struct termios		term;

	if (tcgetattr(STDIN_FILENO, &term) != -1)
	{
		term.c_lflag &= ~ECHOCTL;
		tcsetattr(STDIN_FILENO, TCSAFLUSH, &term);
	}
	sa_int.sa_handler = handle_sigint;
	sa_int.sa_flags = SA_RESTART | SA_NODEFER;
	sigemptyset(&sa_int.sa_mask);
	check_and_warn(sigaction(SIGINT, &sa_int, NULL), "sigaction(SIGINT)");
	sa_quit.sa_handler = SIG_IGN;
	sa_quit.sa_flags = SA_RESTART;
	sigemptyset(&sa_quit.sa_mask);
	check_and_warn(sigaction(SIGQUIT, &sa_quit, NULL), "sigaction(SIGQUIT)");
}

int	handle_signal_and_exit(t_shell *shell, char **command)
{
	if (!*command)
	{
		printf("bye bye <3\n");
		return (0);
	}
	if (g_sigint_received)
	{
		sigint_received(shell);
		free(*command);
		*command = NULL;
		return (1);
	}
	return (2);
}
