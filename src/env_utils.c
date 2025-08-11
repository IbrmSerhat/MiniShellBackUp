/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iaktas <iaktas@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/01 00:00:00 by iaktas            #+#    #+#             */
/*   Updated: 2025/08/01 00:00:00 by iaktas           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

//bunun ne olduğunu ve neden burda olduğunu çözmek gerek
extern	char **environ;

void	init_env_from_environ(t_env **env_list)
{
	int		i;
	char	*equal_sign;
	char	*key;
	char	*value;

	i = 0;
	while (environ[i])
	{
		equal_sign = strchr(environ[i], '=');
		if (equal_sign)
		{
			key = strndup(environ[i], equal_sign - environ[i]);
			value = strdup(equal_sign + 1);
			if (key && value)
				set_env_var(env_list, key, value);
			free(key);
			free(value);
		}
		i++;
	}
}

void	set_env_var(t_env **env_list, char *key, char *value)
{
	t_env	*current;
	t_env	*new_env;

	if (!env_list || !key)
		return ;
	current = *env_list;
	while (current)
	{
		if (strcmp(current->key, key) == 0)
		{
			free(current->value);
			if (value != NULL)
				current->value = strdup(value);
			else
				current->value = strdup("");
			return ;
		}
		current = current->next;
	}
	new_env = malloc(sizeof(t_env));
	if (!new_env)
		return ;
	new_env->key = strdup(key);
	if (value != NULL)
		new_env->value = strdup(value);
	else
		new_env->value = strdup("");
	new_env->next = *env_list;
	*env_list = new_env;
}
