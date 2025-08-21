#ifndef MINISHELL_ERROR_H
#define MINISHELL_ERROR_H

#include "../structs.h"

int handle_fork_error(int fds[2]);
void handle_export_error(t_shell *shell, const char *arg);
void command_not_found_error(t_shell *shell, char *cmd);
void handle_execve_error(char *cmd);
void ft_exit(t_shell *shell, t_command *cmd);
void numeric_argument_error_exit(t_shell *shell, t_command *cmd);
void too_many_argument_error_exit(t_shell *shell, t_command *cmd);
void redirects_error(char *text, t_shell *shell);
void quote_error(void);

#endif // MINISHELL_ERROR_H
