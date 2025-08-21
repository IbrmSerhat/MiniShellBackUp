/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   syntax_check.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iaktas <iaktas@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/21 20:07:30 by iaktas            #+#    #+#             */
/*   Updated: 2025/08/21 20:07:32 by iaktas           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../includes/minishell.h"

int	syntax_check(char *input)
{
	int	i;
	int	single_quotes;
	int	double_quotes;

	i = 0;
	single_quotes = 0;
	double_quotes = 0;
	while (input[i])
	{
		if (input[i] == '\'')
		{
			if (double_quotes == 0)
				single_quotes = !single_quotes;
		}
		else if (input[i] == '\"')
			if (single_quotes == 0)
				double_quotes = !double_quotes;
		i++;
	}
	if (single_quotes != 0 || double_quotes != 0)
		return (0);
	return (1);
}
