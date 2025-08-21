#ifndef MINISHELL_CLEANUP_H
#define MINISHELL_CLEANUP_H

#include "../structs.h"

void cleanup_previous_state(t_shell *shell);
void free_at_exit(t_shell *shell);
void update_exit_status(int idx, int *exit_stat, int cmd_count, int status);
void cleanup_pipeline(t_shell *shell, int **pipes, pid_t *pids, int cmd_count);
void cleanup_pipes(int **pipes, int cmd_count);
void cleanup_partial_pipes(int **pipes, int created_count);
void cleanup_partial_processes(pid_t *pids, int created_count);
void free_env_list(t_env *env);
void free_env_node(t_env *node);
void free_pipeline(t_pipeline *pipeline);
void free_token_array(t_token *tokens);
void free_command_list(t_command *commands);
void free_single_command(t_command *command);
void free_string_array(char **array);
void close_command_fds(t_command *cmd);
void close_all_command_fds(t_shell *shell);
void cleanup_cd_memory(char *old_pwd, char *target_dir);

#endif // MINISHELL_CLEANUP_H
