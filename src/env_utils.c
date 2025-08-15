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

extern char	**environ;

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

static void	update_existing_env(t_env *current, char *value)
{
	free(current->value);
	if (value != NULL)
		current->value = strdup(value);
	else
		current->value = strdup("");
}

static t_env	*find_env_var(t_env *env_list, char *key)
{
	t_env	*current;

	current = env_list;
	while (current)
	{
		if (strcmp(current->key, key) == 0)
			return (current);
		current = current->next;
	}
	return (NULL);
}

static void	create_new_env_var(t_env **env_list, char *key, char *value)
{
	t_env	*new_env;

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

void	set_env_var(t_env **env_list, char *key, char *value)
{
	t_env	*found;

	if (!env_list || !key)
		return ;
	found = find_env_var(*env_list, key);
	if (found)
	{
		update_existing_env(found, value);
		return ;
	}
	create_new_env_var(env_list, key, value);
}
