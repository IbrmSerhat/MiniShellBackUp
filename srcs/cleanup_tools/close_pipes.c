/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   close_pipes.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iaktas <iaktas@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/21 20:03:24 by iaktas            #+#    #+#             */
/*   Updated: 2025/08/21 20:03:25 by iaktas           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

void	close_all_pipes_in_child(int **pipes, int cmd_count)
{
	int	i;
	int	pipe_count;

	pipe_count = cmd_count - 1;
	i = 0;
	while (i < pipe_count)
	{
		close(pipes[i][0]);
		close(pipes[i][1]);
		i++;
	}
}

void	close_all_pipes_in_parent(int **pipes, int cmd_count)
{
	int	i;
	int	pipe_count;

	pipe_count = cmd_count - 1;
	i = 0;
	while (i < pipe_count)
	{
		close(pipes[i][0]);
		close(pipes[i][1]);
		i++;
	}
}
