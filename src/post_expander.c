/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   post_expander.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iaktas <iaktas@student.42istanbul.com.t    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/01 00:00:00 by iaktas            #+#    #+#             */
/*   Updated: 2025/08/11 19:15:03 by iaktas           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

static char	**split_by_whitespace_respect_quotes(char *str)
{
	char	**result;
	int		word_count;
	int		i;
	int		j;
	int		start;
	int		len;
	int		in_single_quote;
	int		in_double_quote;

	if (!str || !*str)
		return (NULL);
	word_count = 0;
	i = 0;
	in_single_quote = 0;
	in_double_quote = 0;
	while (str[i])
	{
		while (str[i] && is_whitespace(str[i]) && !in_single_quote
			&& !in_double_quote)
			i++;
		if (str[i])
		{
			word_count++;
			while (str[i])
			{
				if (str[i] == '\'' && !in_double_quote)
					in_single_quote = !in_single_quote;
				else if (str[i] == '"' && !in_single_quote)
					in_double_quote = !in_double_quote;
				else if (is_whitespace(str[i]) && !in_single_quote
					&& !in_double_quote)
					break ;
				i++;
			}
		}
	}
	if (word_count == 0)
		return (NULL);
	result = malloc(sizeof(char *) * (word_count + 1));
	if (!result)
		return (NULL);
	j = 0;
	i = 0;
	in_single_quote = 0;
	in_double_quote = 0;
	while (str[i] && j < word_count)
	{
		while (str[i] && is_whitespace(str[i]) && !in_single_quote
			&& !in_double_quote)
			i++;
		if (str[i])
		{
			start = i;
			while (str[i])
			{
				if (str[i] == '\'' && !in_double_quote)
					in_single_quote = !in_single_quote;
				else if (str[i] == '"' && !in_single_quote)
					in_double_quote = !in_double_quote;
				else if (is_whitespace(str[i])
					&& !in_single_quote && !in_double_quote)
					break ;
				i++;
			}
			len = i - start;
			result[j] = malloc(len + 1);
			if (!result[j])
			{
				free_array(result);
				return (NULL);
			}
			ft_strlcpy(result[j], str + start, len + 1);
			j++;
		}
	}
	result[j] = NULL;
	return (result);
}

static void	insert_tokens_after(t_token *after_token, char **words)
{
	t_token	*new_token;
	t_token	*current;
	int		i;

	if (!words || !words[0])
		return ;
	current = after_token;
	i = 0;
	while (words[i])
	{
		new_token = create_token(words[i], TOKEN_NONE);
		if (!new_token)
			return ;
		new_token->next = current->next;
		new_token->prev = current;
		if (current->next)
			current->next->prev = new_token;
		current->next = new_token;
		current = new_token;
		i++;
	}
}

void	post_expansion_tokenize(t_token **head)
{
	t_token	*current;
	t_token	*next;
	char	**words;
	int		word_count;
	char	**remaining_words;

	if (!head || !*head)
		return ;
	current = *head;
	while (current)
	{
		next = current->next;
		if (current->type == TOKEN_NONE && current->content)
		{
			words = split_by_whitespace_respect_quotes(current->content);
			if (words)
			{
				word_count = 0;
				while (words[word_count])
					word_count++;
				if (word_count > 1)
				{
					free(current->content);
					current->content = ft_strdup(words[0]);
					remaining_words = words + 1;
					insert_tokens_after(current, remaining_words);
				}
				else if (word_count == 1)
				{
					free(current->content);
					current->content = ft_strdup(words[0]);
				}
				free_array(words);
			}
		}
		current = next;
	}
}
