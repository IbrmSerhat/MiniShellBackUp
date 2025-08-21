#ifndef MINISHELL_PIPELINE_H
#define MINISHELL_PIPELINE_H

#include "../structs.h"

int **create_pipeline_pipes(int cmd_count);
pid_t *execute_pipeline_processes(t_shell *shell, int **pipes, int cmd_count);
void setup_pipeline_child(t_command *cmd, int **pipes, int cmd_count, int cmd_index);
void execute_pipeline_child(t_shell *shell, t_command *cmd);
void execute_external_in_pipeline(t_shell *shell, t_command *cmd);
void close_all_pipes_in_child(int **pipes, int cmd_count);
void close_all_pipes_in_parent(int **pipes, int cmd_count);
void cleanup_pipeline(t_shell *shell, int **pipes, pid_t *pids, int cmd_count);
void cleanup_pipes(int **pipes, int cmd_count);
void cleanup_partial_pipes(int **pipes, int created_count);
void cleanup_partial_processes(pid_t *pids, int created_count);

#endif // MINISHELL_PIPELINE_H
