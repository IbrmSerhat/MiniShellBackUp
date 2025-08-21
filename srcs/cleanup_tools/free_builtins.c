/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free_builtins.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iaktas <iaktas@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/21 20:03:27 by iaktas            #+#    #+#             */
/*   Updated: 2025/08/21 20:03:29 by iaktas           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

void	cleanup_cd_memory(char *old_pwd, char *target_dir)
{
	if (old_pwd)
		free(old_pwd);
	if (target_dir)
		free(target_dir);
}
