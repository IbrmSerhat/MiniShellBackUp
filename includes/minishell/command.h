#ifndef MINISHELL_COMMAND_H
#define MINISHELL_COMMAND_H

#include "../structs.h"

typedef struct s_token t_token;
typedef struct s_command t_command;
typedef struct s_shell t_shell;

int builds_commands_from_pipeline(t_shell *shell);
int extract_command_and_args(t_command *cmd, t_token *token_list);
void extract_redirections_and_heredocs(t_command *cmd, t_token *token_list);
t_command *create_command_from_tokens(t_token *token_list);
int fill_command_arguments(t_command *cmd, t_token *token_list, int arg_count);
void add_heredoc_delimiter(t_command *cmd, const char *delimiter);
int argument_counter(t_token *token_list);
int cleanup_and_return_error(t_shell *shell);
int is_heredoc_delimeter(t_token *token);

#endif // MINISHELL_COMMAND_H
