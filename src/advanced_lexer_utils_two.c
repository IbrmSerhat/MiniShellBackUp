/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   advanced_lexer_utils_two.c                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iaktas <iaktas@student.42istanbul.com.t    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/15 12:23:47 by iaktas            #+#    #+#             */
/*   Updated: 2025/08/15 12:29:20 by iaktas           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

int	find_quote_end(char *input, int start, char quote_char)
{
	int	i;

	i = start + 1;
	while (input[i])
	{
		if (input[i] == quote_char)
			return (i);
		i++;
	}
	return (-1);
}

t_token_types	get_advanced_token_type(char *str)
{
	if (ft_strncmp(str, "|", 2) == 0)
		return (TOKEN_PIPE);
	else if (ft_strncmp(str, "<<", 3) == 0)
		return (TOKEN_HEREDOC);
	else if (ft_strncmp(str, ">>", 3) == 0)
		return (TOKEN_APPEND);
	else if (ft_strncmp(str, "<", 2) == 0)
		return (TOKEN_REDIRECT_IN);
	else if (ft_strncmp(str, ">", 2) == 0)
		return (TOKEN_REDIRECT_OUT);
	else
		return (TOKEN_NONE);
}
