/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   quote_remover.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iaktas <iaktas@student.42istanbul.com.t    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/01 00:00:00 by iaktas            #+#    #+#             */
/*   Updated: 2025/08/11 19:17:59 by iaktas           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

static char	*remove_paired_quotes(char *str)
{
	char	*result;
	int		i;
	int		j;
	int		len;
	int		in_double_quote;

	if (!str)
		return (NULL);
	len = ft_strlen(str);
	result = malloc(len + 1);
	if (!result)
		return (NULL);
	i = 0;
	j = 0;
	in_double_quote = 0;
	while (str[i])
	{
		if (str[i] == '"' && !in_double_quote)
		{
			in_double_quote = 1;
			i++;
		}
		else if (str[i] == '"' && in_double_quote)
		{
			in_double_quote = 0;
			i++;
		}
		else if (str[i] == '\'' && !in_double_quote)
		{
			i++;
			while (str[i] && str[i] != '\'')
			{
				result[j] = str[i];
				j++;
				i++;
			}
			if (str[i] == '\'')
				i++;
		}
		else
		{
			result[j] = str[i];
			j++;
			i++;
		}
	}
	result[j] = '\0';
	return (result);
}

void	remove_quotes_from_tokens(t_token *tokens)
{
	t_token	*current;
	char	*cleaned_content;

	current = tokens;
	while (current)
	{
		if (current->content)
		{
			cleaned_content = remove_paired_quotes(current->content);
			if (cleaned_content)
			{
				free(current->content);
				current->content = cleaned_content;
			}
		}
		current = current->next;
	}
}
