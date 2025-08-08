/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   viewer_main.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: iaktas <iaktas@student.42istanbul.com.t    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/08 12:03:28 by iaktas            #+#    #+#             */
/*   Updated: 2025/08/08 12:03:32 by iaktas           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"
#include <readline/readline.h>
#include <readline/history.h>

void	print_welcome_message(void)
{
	printf("\x1b[32m");
	printf("╔═══════════════════════════════════════════════════════════════════════╗\n");
	printf("║                    MINISHELL PIPELINE VIEWER                          ║\n");
	printf("║                                                                       ║\n");
	printf("║ Interactive tool to visualize token processing pipeline:              ║\n");
	printf("║   • Advanced Lexing                                                   ║\n");
	printf("║   • Variable Expansion                                                ║\n");
	printf("║   • Quote Removal                                                     ║\n");
	printf("║   • Post-Expansion Tokenization                                       ║\n");
	printf("║   • Pipeline Token Separation                                         ║\n");
	printf("║   • Token Classification (CMD/ARG/FILE)                               ║\n");
	printf("║                                                                       ║\n");
	printf("║ Commands:                                                             ║\n");
	printf("║   exit, quit  - Exit the viewer                                       ║\n");
	printf("║   clear       - Clear screen                                          ║\n");
	printf("║   help        - Show this help                                        ║\n");
	printf("║   <command>   - Process command through pipeline                      ║\n");
	printf("╚═══════════════════════════════════════════════════════════════════════╝\n");
	printf("\x1b[0m\n");
}

void	print_help(void)
{
	printf("\n📚 HELP - Pipeline Viewer Commands:\n");
	printf("═══════════════════════════════════════════════════════════════════\n");
	printf("Basic Commands:\n");
	printf("  exit, quit     Exit the pipeline viewer\n");
	printf("  clear          Clear the terminal screen\n");
	printf("  help           Show this help message\n");
	printf("  set VAR=value  Set environment variable\n");
	printf("  env            Show current environment variables\n");
	printf("\n");
	printf("Example Commands to Test:\n");
	printf("  echo \"hello world\"                     # Simple command with quotes\n");
	printf("  ls -la | grep minishell                # Pipeline with command\n");
	printf("  export VAR=value                       # Variable assignment\n");
	printf("  echo $HOME/test                        # Variable expansion\n");
	printf("  cat < input.txt > output.txt           # Input/output redirection\n");
	printf("  echo 'single' \"double\" unquoted       # Mixed quoting\n");
	printf("  ls && echo success || echo fail        # Logical operators\n");
	printf("  (echo group)                           # Grouped commands\n");
	printf("\n");
	printf("The viewer will show each processing stage with detailed output.\n");
	printf("═══════════════════════════════════════════════════════════════════\n");
}

void	handle_set_command(char *input, t_env **env_list)
{
	char *equal_sign;
	char *var_name;
	char *var_value;

	if (strncmp(input, "set ", 4) != 0)
		return;

	equal_sign = strchr(input + 4, '=');
	if (!equal_sign)
	{
		printf("❌ Invalid syntax. Use: set VAR=value\n");
		return;
	}

	var_name = strndup(input + 4, equal_sign - (input + 4));
	var_value = strdup(equal_sign + 1);

	if (!var_name || !var_value)
	{
		printf("❌ Memory allocation failed\n");
		free(var_name);
		free(var_value);
		return;
	}

	set_env_var(env_list, var_name, var_value);
	printf("✅ Set %s=%s\n", var_name, var_value);

	free(var_name);
	free(var_value);
}

void	handle_env_command(t_env *env_list)
{
	t_env *current;
	int count;

	printf("\n🌍 ENVIRONMENT VARIABLES:\n");
	printf("┌─────┬─────────────────┬────────────────────────────────────────┐\n");
	printf("│ No. │ Variable        │ Value                                  │\n");
	printf("├─────┼─────────────────┼────────────────────────────────────────┤\n");

	current = env_list;
	count = 1;
	while (current)
	{
		char value_display[37];
		
		if (!current->value || current->value[0] == '\0')
			snprintf(value_display, 37, "<empty>");
		else if (strlen(current->value) > 35)
		{
			strncpy(value_display, current->value, 32);
			value_display[32] = '.';
			value_display[33] = '.';
			value_display[34] = '.';
			value_display[35] = '\0';
		}
		else
			strncpy(value_display, current->value, 36);

		printf("│ %-3d │ %-15s │ %-38s │\n", count, current->key, value_display);
		current = current->next;
		count++;
	}
	printf("└─────┴─────────────────┴────────────────────────────────────────┘\n");
}

int	main(void)
{
	char	*input;
	t_env	*env_list;

	// Initialize environment
	env_list = NULL;
	init_env_from_environ(&env_list);

	print_welcome_message();

	while (1)
	{
		input = readline("\n🔧 minishell-viewer> ");
		
		if (!input)
		{
			printf("\n👋 Goodbye!\n");
			break;
		}

		if (strlen(input) > 0)
			add_history(input);

		// Handle special commands
		if (strcmp(input, "exit") == 0 || strcmp(input, "quit") == 0)
		{
			free(input);
			printf("👋 Goodbye!\n");
			break;
		}
		else if (strcmp(input, "clear") == 0)
		{
			system("clear");
			print_welcome_message();
		}
		else if (strcmp(input, "help") == 0)
		{
			print_help();
		}
		else if (strncmp(input, "set ", 4) == 0)
		{
			handle_set_command(input, &env_list);
		}
		else if (strcmp(input, "env") == 0)
		{
			handle_env_command(env_list);
		}
		else if (strlen(input) > 0)
		{
			// Process through pipeline
			process_and_display_input(input, env_list);
		}

		free(input);
	}

	// Cleanup
	free_env_list(env_list);
	clear_history();
	
	return (0);
}
