/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expander.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iaktas <iaktas@student.42istanbul.com.t    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/01 00:00:00 by iaktas            #+#    #+#             */
/*   Updated: 2025/08/08 13:00:18 by iaktas           ###   ########.fr       */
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

static char	*expand_variable(char *var_name, t_env *env)
{
	char	*value;
	
	if (!var_name)
		return (ft_strdup(""));
	
	value = get_env_value(env, var_name);
	if (value)
		return (ft_strdup(value));
	
	return (ft_strdup(""));
}

static char	*expand_single_quotes(char *content)
{
	int		len;
	char	*result;
	
	// Single quotes preserve everything literally - no expansion
	// Remove the quotes and return the content
	len = ft_strlen(content);
	if (len >= 2 && content[0] == '\'' && content[len - 1] == '\'')
	{
		result = malloc(len - 1);
		if (!result)
			return (NULL);
		ft_strlcpy(result, content + 1, len - 1);
		return (result);
	}
	return (ft_strdup(content));
}

static char	*expand_double_quotes(char *content, t_env *env)
{
	char	*result;
	char	*temp;
	char	*var_name;
	char	*var_value;
	int		i;
	int		j;
	int		var_end;
	
	result = ft_strdup("");
	if (!result)
		return (NULL);
	
	i = 1; // Skip opening quote
	while (content[i] && content[i] != '"')
	{
		if (content[i] == '$' && content[i + 1] && is_valid_var_char(content[i + 1]))
		{
			// Extract and expand variable
			var_name = extract_var_name(content, i + 1, &var_end);
			var_value = expand_variable(var_name, env);
			
			temp = ft_strjoin(result, var_value);
			free(result);
			free(var_name);
			free(var_value);
			result = temp;
			
			i = var_end;
		}
		else
		{
			// Regular character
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
	
	// Return without quotes - expansion removes quotes
	return (result);
}

static char	*expand_unquoted(char *content, t_env *env)
{
	char	*result;
	char	*temp;
	char	*var_name;
	char	*var_value;
	int		i;
	int		j;
	int		var_end;
	
	result = ft_strdup("");
	if (!result)
		return (NULL);
	
	i = 0;
	while (content[i])
	{
		if (content[i] == '$' && content[i + 1] && is_valid_var_char(content[i + 1]))
		{
			// Extract and expand variable
			var_name = extract_var_name(content, i + 1, &var_end);
			var_value = expand_variable(var_name, env);
			
			temp = ft_strjoin(result, var_value);
			free(result);
			free(var_name);
			free(var_value);
			result = temp;
			
			i = var_end;
		}
		else
		{
			// Regular character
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

char	*expand_token_content(char *content, t_env *env)
{
	char	*expanded;
	
	if (!content || !*content)
		return (ft_strdup(""));
	
	// Check if it's a single quoted string
	if (content[0] == '\'' && content[ft_strlen(content) - 1] == '\'')
	{
		expanded = expand_single_quotes(content);
	}
	// Check if it's a double quoted string
	else if (content[0] == '"' && content[ft_strlen(content) - 1] == '"')
	{
		expanded = expand_double_quotes(content, env);
	}
	// Unquoted string
	else
	{
		expanded = expand_unquoted(content, env);
	}
	
	return (expanded);
}

void	expand_tokens(t_token *tokens, t_env *env)
{
	t_token	*current;
	char	*expanded_content;
	
	current = tokens;
	while (current)
	{
		// Only expand TOKEN_NONE tokens (word tokens)
		if (current->type == TOKEN_NONE)
		{
			expanded_content = expand_token_content(current->content, env);
			if (expanded_content)
			{
				free(current->content);
				current->content = expanded_content;
			}
		}
		current = current->next;
	}
}
