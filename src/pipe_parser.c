/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipe_parser.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iaktas <iaktas@student.42istanbul.com.t    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/01 00:00:00 by iaktas            #+#    #+#             */
/*   Updated: 2025/08/01 15:14:32 by iaktas           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

static t_command	*create_new_command(void)
{
	t_command	*cmd;

	cmd = malloc(sizeof(t_command));
	if (!cmd)
		return (NULL);
	cmd->arguments = NULL;
	cmd->input_file = NULL;
	cmd->output_file = NULL;
	cmd->append_mode = 0;
	cmd->next = NULL;
	return (cmd);
}

static int	count_command_args(t_token *start, t_token *end)
{
	int		count;
	t_token	*current;

	count = 0;
	current = start;
	while (current != end)
	{
		if (current->type == TOKEN_NONE)
		{
			count++;
		}
		else if (current->type == TOKEN_REDIRECT_IN || 
				 current->type == TOKEN_REDIRECT_OUT ||
				 current->type == TOKEN_APPEND ||
				 current->type == TOKEN_HEREDOC)
		{
			// Skip redirection operator and filename
			if (current->next && current->next->type == TOKEN_NONE)
				current = current->next; // Skip the filename
		}
		
		if (current)
			current = current->next;
		else
			break;
	}
	return (count);
}

static char	**extract_command_args(t_token *start, t_token *end)
{
	char	**args;
	int		arg_count;
	int		i;
	t_token	*current;

	arg_count = count_command_args(start, end);
	if (arg_count == 0)
		return (NULL);

	args = malloc(sizeof(char *) * (arg_count + 1));
	if (!args)
		return (NULL);

	i = 0;
	current = start;
	while (current != end && i < arg_count)
	{
		if (current->type == TOKEN_NONE)
		{
			// Regular argument
			args[i] = ft_strdup(current->content);
			if (!args[i])
			{
				free_array(args);
				return (NULL);
			}
			i++;
		}
		else if (current->type == TOKEN_REDIRECT_IN || 
				 current->type == TOKEN_REDIRECT_OUT ||
				 current->type == TOKEN_APPEND ||
				 current->type == TOKEN_HEREDOC)
		{
			// Skip redirection operator and filename
			if (current->next && current->next->type == TOKEN_NONE)
				current = current->next; // Skip the filename
		}
		
		if (current)
			current = current->next;
		else
			break;
	}
	args[i] = NULL;
	return (args);
}

static void	extract_redirections(t_token *start, t_token *end, t_command *cmd)
{
	t_token	*current;

	current = start;
	while (current != end)
	{
		if (current->type == TOKEN_REDIRECT_IN && current->next && 
			current->next->type == TOKEN_NONE)
		{
			if (cmd->input_file)
				free(cmd->input_file);
			cmd->input_file = ft_strdup(current->next->content);
		}
		else if (current->type == TOKEN_REDIRECT_OUT && current->next && 
				 current->next->type == TOKEN_NONE)
		{
			if (cmd->output_file)
				free(cmd->output_file);
			cmd->output_file = ft_strdup(current->next->content);
			cmd->append_mode = 0;
		}
		else if (current->type == TOKEN_APPEND && current->next && 
				 current->next->type == TOKEN_NONE)
		{
			if (cmd->output_file)
				free(cmd->output_file);
			cmd->output_file = ft_strdup(current->next->content);
			cmd->append_mode = 1;
		}
		else if (current->type == TOKEN_HEREDOC && current->next && 
				 current->next->type == TOKEN_NONE)
		{
			// Handle heredoc - for now treat like input redirection
			if (cmd->input_file)
				free(cmd->input_file);
			cmd->input_file = ft_strdup(current->next->content);
		}
		
		if (current)
			current = current->next;
		else
			break;
	}
}

static t_token	*find_next_pipe(t_token *start)
{
	t_token	*current;

	current = start;
	while (current)
	{
		if (current->type == TOKEN_PIPE)
			return (current);
		current = current->next;
	}
	return (NULL);
}

t_command	*pipe_parser(t_token *tokens)
{
	t_command	*head;
	t_command	*current;
	t_command	*new_cmd;
	t_token		*segment_start;
	t_token		*segment_end;

	if (!tokens)
		return (NULL);

	head = NULL;
	current = NULL;
	segment_start = tokens;

	while (segment_start)
	{
		// Find the end of this command segment (until next pipe or end)
		segment_end = find_next_pipe(segment_start);
		
		// Create new command
		new_cmd = create_new_command();
		if (!new_cmd)
		{
			free_commands(head);
			return (NULL);
		}

		// Extract arguments and redirections for this segment
		new_cmd->arguments = extract_command_args(segment_start, segment_end);
		extract_redirections(segment_start, segment_end, new_cmd);

		// Add to command list
		if (!head)
		{
			head = new_cmd;
			current = new_cmd;
		}
		else
		{
			current->next = new_cmd;
			current = new_cmd;
		}

		// Move to next segment
		if (segment_end)
			segment_start = segment_end->next; // Skip the pipe
		else
			segment_start = NULL;
	}

	return (head);
}
