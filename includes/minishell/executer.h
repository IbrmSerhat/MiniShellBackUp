#ifndef MINISHELL_EXECUTER_H
#define MINISHELL_EXECUTER_H

#include "../structs.h"

void executer(t_shell *shell);
int ft_strcmp(const char *s1, const char *s2);
int setup_file_descriptors(t_shell *shell);
int setup_command_fds(t_command *cmd);
int setup_output_redirection(t_command *cmd);
int setup_input_redirection(t_command *cmd);
void execute_single_command(t_shell *shell, t_command *cmd);
void execute_pipeline_commands(t_shell *shell, int cmd_count);

#endif // MINISHELL_EXECUTER_H
