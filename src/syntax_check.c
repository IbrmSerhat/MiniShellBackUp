/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   syntax_check.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iaktas <iaktas@student.42istanbul.com.t    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/13 11:53:58 by iaktas            #+#    #+#             */
/*   Updated: 2025/08/13 12:05:31 by iaktas           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

int		syntax_check(char *input)
{
	int i = 0;
	int single_quotes = 0;
	int double_quotes = 0;

	while (input[i])
	{
		if (input[i] == '\'')
		{
			if (double_quotes == 0) // Eğer çift tırnak içinde değilsek
			{
				single_quotes = !single_quotes; // Tek tırnak sayacını tersine çevir
			}
		}
		else if (input[i] == '\"')
		{
			if (single_quotes == 0) // Eğer tek tırnak içinde değilsek
			{
				double_quotes = !double_quotes; // Çift tırnak sayacını tersine çevir
			}
		}
		i++;
	}

	if (single_quotes != 0 || double_quotes != 0)
	{
		// Kapanışı olmayan tırnak varsa
		printf("Syntax hatası: Kapanmamış tırnak işareti.\n");
		return (0);
	}
	return (1);
}
