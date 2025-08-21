#ifndef MINISHELL_PARSER_H
#define MINISHELL_PARSER_H

#include "../structs.h"

char *check_redirects_strings(t_token *tokens);
void mark_eof_tokens(t_token *tokens);
void improved_expand_tokens(t_token *tokens, t_env *env);
int is_valid_var_char(char c);
char *extract_var_name(char *str, int start, int *end);
char *get_var_value(char *var_name, t_env *env);
void add_token_to_list(t_token **head, t_token *new_token);
t_token *create_token(char *content, t_token_types type);
t_pipeline *split_by_pipes(t_token *tokens);
void free_pipeline(t_pipeline *pipeline);
void fill_pipeline_segments(t_pipeline *pipeline, t_token *tokens);
void post_expansion_tokenize(t_token **head);
char **split_by_whitespace_respect_quotes(char *str);
int skip_ws(char *s, int i);
void remove_quotes_from_tokens(t_token *tokens);
int syntax_check(char *input);
void classify_pipeline_tokens(t_pipeline *pipeline);
void free_array(char **array);
t_pipeline *process_input(char *input, t_shell *shell);
void link_tokens(t_token *tokens[], int count);
void print_shell_info(t_shell *shell);
const char *get_token_type_name(t_token_types type);
void print_commands_only(t_shell *shell);

#endif // MINISHELL_PARSER_H
