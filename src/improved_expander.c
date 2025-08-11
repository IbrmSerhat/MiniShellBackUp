/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   improved_expander.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iaktas <iaktas@student.42istanbul.com.t    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/01 00:00:00 by iaktas            #+#    #+#             */
/*   Updated: 2025/08/11 16:27:21 by iaktas           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

static int	is_valid_var_char(char c)
{
	return (ft_isalnum(c) || c == '_');
}

static char	*extract_var_name(char *str, int start, int *end)
{
	int		i;
	char	*var_name;
	int		len;

	i = start;
	while (str[i] && is_valid_var_char(str[i]))
		i++;
	*end = i;
	len = i - start;
	if (len == 0)
		return (NULL);
	var_name = malloc(len + 1);
	if (!var_name)
		return (NULL);
	ft_strlcpy(var_name, str + start, len + 1);
	return (var_name);
}

static char	*get_var_value(char *var_name, t_env *env)
{
	char	*value;

	if (!var_name)
		return (ft_strdup(""));
	value = get_env_value(env, var_name);
	if (value)
		return (ft_strdup(value));
	return (ft_strdup(""));
}

static char	*expand_variables_only(char *content, t_env *env)
{
	char	*result;
	char	*temp;
	char	*var_name;
	char	*var_value;
	int		i;
	int		j;
	int		var_end;
	int		in_single_quotes;
	int		in_double_quotes;

	result = ft_strdup("");
	if (!result)
		return (NULL);
	i = 0;
	in_single_quotes = 0;
	in_double_quotes = 0;
	while (content[i])
	{
		if (content[i] == '"' && !in_single_quotes)
		{
			in_double_quotes = !in_double_quotes;
			temp = malloc(ft_strlen(result) + 2);
			if (!temp)
			{
				free(result);
				return (NULL);
			}
			ft_strlcpy(temp, result, ft_strlen(result) + 1);
			j = ft_strlen(temp);
			temp[j] = content[i];
			temp[j + 1] = '\0';
			free(result);
			result = temp;
			i++;
		}
		else if (content[i] == '\'' && !in_double_quotes)
		{
			in_single_quotes = !in_single_quotes;
			temp = malloc(ft_strlen(result) + 2);
			if (!temp)
			{
				free(result);
				return (NULL);
			}
			ft_strlcpy(temp, result, ft_strlen(result) + 1);
			j = ft_strlen(temp);
			temp[j] = content[i];
			temp[j + 1] = '\0';
			free(result);
			result = temp;
			i++;
		}
		else if (content[i] == '$' && !in_single_quotes && content[i + 1] && is_valid_var_char(content[i + 1]))
		{
			var_name = extract_var_name(content, i + 1, &var_end);
			var_value = get_var_value(var_name, env);
			temp = ft_strjoin(result, var_value);
			free(result);
			free(var_name);
			free(var_value);
			result = temp;
			i = var_end;
		}
		else
		{
			temp = malloc(ft_strlen(result) + 2);
			if (!temp)
			{
				free(result);
				return (NULL);
			}
			ft_strlcpy(temp, result, ft_strlen(result) + 1);
			j = ft_strlen(temp);
			temp[j] = content[i];
			temp[j + 1] = '\0';
			free(result);
			result = temp;
			i++;
		}
	}
	
	return (result);
}

void	improved_expand_tokens(t_token *tokens, t_env *env)
{
	t_token	*current;
	char	*expanded_content;

	current = tokens;
	while (current)
	{
		if (current->type == TOKEN_NONE)
		{
			expanded_content = expand_variables_only(current->content, env);
			if (expanded_content)
			{
				free(current->content);
				current->content = expanded_content;
			}
		}
		current = current->next;
	}
}

void	print_pipeline_structure(t_pipeline *pipeline)
{
	int	i;

	if (!pipeline)
	{
		printf("❌ Pipeline is NULL\n");
		return;
	}
	printf("\n🔗 PIPELINE STRUCTURE ANALYSIS:\n");
	printf("═══════════════════════════════════════════════════════════════\n");
	printf("📊 Total pipe operators found: %d\n", pipeline->count - 1);
	printf("📊 Total command segments: %d\n", pipeline->count);
	printf("═══════════════════════════════════════════════════════════════\n");

	for (i = 0; i < pipeline->count; i++)
	{
		printf("\n🏷️  TOKEN LIST [%d]:\n", i);
		printf("─────────────────────────────────────────────────────────────\n");
		
		if (pipeline->token_lists[i])
		{
			t_token *current = pipeline->token_lists[i];
			int token_count = 0;
			
			printf("┌─────┬─────────────────┬────────────────────────────────────────┐\n");
			printf("│ No. │ Type            │ Content                                │\n");
			printf("├─────┼─────────────────┼────────────────────────────────────────┤\n");
			
			while (current)
			{
				char *type_str;
				char content_display[37];
				
				// Get type string
				if (current->type == TOKEN_NONE)
					type_str = "NONE";
				else if (current->type == TOKEN_REDIRECT_IN)
					type_str = "RED_L";
				else if (current->type == TOKEN_REDIRECT_OUT)
					type_str = "REDIRECT_OUT";
				else if (current->type == TOKEN_APPEND)
					type_str = "APPEND";
				else if (current->type == TOKEN_HEREDOC)
					type_str = "HEREDOC";
				else
					type_str = "OTHER";

				// Prepare content display
				if (!current->content || current->content[0] == '\0')
					snprintf(content_display, 37, "<empty>");
				else if (strlen(current->content) > 35)
				{
					strncpy(content_display, current->content, 32);
					content_display[32] = '.';
					content_display[33] = '.';
					content_display[34] = '.';
					content_display[35] = '\0';
				}
				else
					strncpy(content_display, current->content, 36);

				printf("│ %-3d │ %-15s │ %-38s │\n", token_count + 1, type_str, content_display);
				current = current->next;
				token_count++;
			}
			
			printf("└─────┴─────────────────┴────────────────────────────────────────┘\n");
			printf("📊 Tokens in this segment: %d\n", token_count);
		}
		else
		{
			printf("⚠️  This segment is empty (NULL)\n");
		}
	}
	
	printf("\n═══════════════════════════════════════════════════════════════\n");
	printf("✅ Pipeline analysis completed!\n");
}

