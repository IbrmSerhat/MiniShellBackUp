#ifndef MINISHELL_HEREDOC_H
#define MINISHELL_HEREDOC_H

#include "../structs.h"

int setup_heredoc_fds(t_command *cmd);
void execute_heredoc_parent(t_command *cmd, int fds[2], pid_t pid);
void execute_heredoc_child(t_command *cmd, int fds[2]);
void handle_heredoc_input(t_command *cmd, int write_fd);
void process_single_heredoc(char *delimiter, int write_fd);
void process_single_heredoc_ignore(char *delimiter, int write_fd);

#endif // MINISHELL_HEREDOC_H
