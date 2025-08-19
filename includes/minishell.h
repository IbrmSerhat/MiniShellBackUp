/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iaktas <iaktas@student.42istanbul.com.t    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/15 00:00:00 by iaktas            #+#    #+#             */
/*   Updated: 2025/08/17 17:11:47 by iaktas           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>
# include <string.h>
# include <sys/wait.h>
# include <signal.h>
# include <errno.h>
# include <readline/readline.h>
# include <readline/history.h>
# include "../libft/libft.h"

# define PROMPT "minishell$ "
# define MAX_TOKENS 1024

/* Token types */
typedef enum e_token_types
{
	TOKEN_NONE,
	TOKEN_WORD,
	TOKEN_COMMAND,
	TOKEN_ARGUMENT,
	TOKEN_FILE,
	TOKEN_PIPE,
	TOKEN_REDIRECT_IN,
	TOKEN_REDIRECT_OUT,
	TOKEN_APPEND,
	TOKEN_HEREDOC,
	TOKEN_EOF,
	TOKEN_EOF_QUOTE,
}	t_token_types;

/* Environment structure */
typedef struct s_env
{
	char			*key;
	char			*value;
	struct s_env	*next;
}	t_env;

/* Token structure */
typedef struct s_token
{
	char			*content;
	t_token_types	type;
	struct s_token	*prev;
	struct s_token	*next;
	
}	t_token;

/* Command structure */
typedef struct s_command
{
	char				**arguments;
	char				*input_file;
	char				*output_file;
	int					append_mode;
	struct s_command	*next;
}	t_command;

/* Main shell structure */
typedef struct s_shell
{
	t_env	*environment;
	int		exit_status;
}	t_shell;

/* Pipeline structure for token lists separated by pipes */
typedef struct s_pipeline
{
	t_token	**token_lists;  // Array of token list pointers
	int		*heredoc_count; // Number of segments in the pipeline
	int		count;          // Number of commands in pipeline
}	t_pipeline;

/* Global variable for signal handling */
extern int	g_signal_flag;

/* Function prototypes */

/* main.c */
void	shell_loop(t_shell *shell);

/* lexer.c */
t_token	*lexer(char *input);
void	free_tokens(t_token *tokens);
void	add_token_to_list(t_token **head, t_token *new_token);

/* lexer_utils.c */
t_token	*create_token(char *content, t_token_types type);

/* advanced_lexer_utils.c */
int		is_whitespace(char c);
int		is_quote(char c);
int		is_redirect_operator(char c);
int		is_pipe(char c);
int		skip_whitespace(char *input, int *i);

/* advanced_lexer.c */
t_token	*advanced_lexer(char *input);

/* improved_expander.c */
void	improved_expand_tokens(t_token *tokens, t_env *env);

/* post_expander.c */
void	post_expansion_tokenize(t_token **head);

/* quote_remover.c */
void	remove_quotes_from_tokens(t_token *tokens);

/* parser.c */
t_command	*parser(t_token *tokens);

/* parser_utils.c */
void		free_commands(t_command *cmd_list);

/* pipe_parser.c */
t_command	*pipe_parser(t_token *tokens);

/* pipeline_tokenizer.c */
t_pipeline	*split_by_pipes(t_token *tokens);
void		free_pipeline(t_pipeline *pipeline);


/* token_classifier.c */
void		classify_pipeline_tokens(t_pipeline *pipeline);

/* print_debug.c */
void		print_tokens(t_token *tokens);
void		print_commands(t_command *cmd_list);
void		print_parsed_input(t_token *tokens, t_command *cmd_list);

/* utils.c */
void		free_array(char **array);

/* Environment utils */
void		init_env_from_environ(t_env **env_list);
void		set_env_var(t_env **env_list, char *key, char *value);

/* Interactive viewer */
void		process_and_display_input(char *input, t_env *env_list);
void		print_stage_header(const char *stage_name, const char *description);
void		print_original_tokens(t_token *tokens);
void		print_classified_pipeline(t_pipeline *pipeline);
void		print_pipeline_structure(t_pipeline *pipeline);

/* eof_check */
void	mark_eof_tokens(t_token *tokens);

/* Syntax Check */
int		syntax_check(char *input);

/* Redirects Check */
int		check_redirects(t_token *tokens);

/* Advanced Lexer Utils TWO*/
int		find_quote_end(char *input, int start, char quote_char);
t_token_types	get_advanced_token_type(char *str);
char	*extract_quoted_string(char *input, int *i);
char	*extract_word_until_delimiter(char *input, int *i);
char	*extract_operator(char *input, int *i);

/* improved_expander_utils.c */
int	is_valid_var_char(char c);
char	*extract_var_name(char *str, int start, int *end);
char	*get_var_value(char *var_name, t_env *env);

/* Pipeline_tokenizer_utils.c*/
void	fill_pipeline_segments(t_pipeline *pipeline, t_token *tokens);

/* post_expander_utils.c*/
char	**split_by_whitespace_respect_quotes(char *str);

/* post_expander_utils_two.c */
int	skip_ws(char *s, int i);

/* env_utils_two */
void		free_env_list(t_env *env);
char		*get_env_value(t_env *env, char *key);
void		set_env_value(t_env **env, char *key, char *value);
void		print_env(t_env *env);
t_env		*copy_env(char **envp);

#endif
