#ifndef MINISHELL_MAIN_H
#define MINISHELL_MAIN_H

#include "../structs.h"
#include "../defines.h"

int add_key_value_pair(t_env **env, char *env_pair);
int extract_key_value(char *env_pair, char **key, char **val);
t_env *create_env_node(char *key, char *val);
t_env *create_env_node_empty(void);
void add_new_env_node(t_env **env, t_env *tail);
void init_shell(t_shell *shell, char **env);
t_env *init_env(char **env);
void init_signal(void);
void init_simple_signal(int signo);
void process_command(t_shell *shell, char *command);
char *build_prompt(void);
void shell_loop(t_shell *shell);
int is_exit(t_shell *shell);

#endif // MINISHELL_MAIN_H
