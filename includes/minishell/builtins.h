#ifndef MINISHELL_BUILTINS_H
#define MINISHELL_BUILTINS_H

#include "../structs.h"

void execute_builtin_pwd(t_shell *shell, t_command *cmd);
void execute_builtin_env(t_shell *shell, t_command *cmd);
void execute_builtin_echo(t_shell *shell, t_command *cmd);
int is_valid_echo_flag(const char *arg);
int is_dollar_question_mark(t_shell *shell, const char *arg);
void execute_builtin_exit(t_shell *shell, t_command *cmd);
int is_valid_number(const char *str);
void execute_builtin_cd(t_shell *shell, t_command *cmd);
char *get_target_directory(t_shell *shell, const char *target_path);
char *get_home_directory(t_shell *shell);
char *expand_home_path(t_shell *shell, const char *target_path);
int change_directory_safely(t_shell *shell, char *target_dir, char *old_pwd);
void execute_builtin_export(t_shell *shell, t_command *cmd);
void print_export_variables(t_env *env);
int process_export_arguments(t_shell *shell, const char *arg);
int process_assignment(t_shell *shell, const char *arg, char *equal_pos);
int process_mark_for_export(t_shell *shell, const char *key);
int is_valid_identifier_export(const char *str);
void execute_builtin_unset(t_shell *shell, t_command *cmd);
int is_builtin_command(const char *cmd);
void execute_builtin(t_shell *shell, t_command *cmd);
void restore_builtin_redirections(int saved_fds[2]);
void call_builtin_function(t_shell *shell, t_command *cmd);
void setup_builtin_redirections(t_command *cmd, int saved_fds[2]);
char *get_env_value(t_env *env, const char *key);
void set_env_variable(t_env **env, const char *key, const char *val);
void update_pwd_env(t_shell *shell, char *old_pwd);
void remove_env_variable(t_env **env, const char *key);
int cmd_counter_except_first(t_command *cmd);

#endif // MINISHELL_BUILTINS_H
