#ifndef MINISHELL_LEXER_H
#define MINISHELL_LEXER_H

#include "../structs.h"

t_token *advanced_lexer(char *input);
int is_whitespace(char c);
int is_quote(char c);
int is_redirect_operator(char c);
int is_pipe(char c);
int skip_whitespace(char *input, int *i);
int find_quote_end(char *input, int start, char quote_char);
t_token_types get_advanced_token_type(char *str);
char *extract_quoted_string(char *input, int *i);
char *extract_word_until_delimiter(char *input, int *i);
char *extract_operator(char *input, int *i);

#endif // MINISHELL_LEXER_H
