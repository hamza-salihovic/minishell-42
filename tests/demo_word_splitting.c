#include "../includes/minishell.h"

// Global variable needed by some utility functions
int g_exit_status = 0;

int main(void)
{
	printf("%s%s%s\n", "\033[1m\033[35m", "EXTRACT_STR_FOR_SPLIT DEMO", "\033[0m");
	printf("%s%s%s\n", "\033[33m", "============================", "\033[0m");
	
	// Example inputs that would come from shell expansion
	char *test_inputs[] = {
		"echo hello world",
		"'echo hello world' more",
		"\"ls -la\" /tmp",
		"cat 'file with spaces.txt'",
		"echo 'hello world' \"and more\"",
		"ls *.c",
		"   echo   hello   ",
		NULL
	};
	
	int i = 0;
	while (test_inputs[i])
	{
		char *result = extract_str_for_split(test_inputs[i]);
		printf("\nInput:  \"%s\"\n", test_inputs[i]);
		printf("First word extracted: \"%s\"\n", result ? result : "(null)");
		
		// Show what remains after extraction
		char *remaining = test_inputs[i];
		// Skip leading spaces
		while (*remaining == ' ')
			remaining++;
		// Skip the extracted portion
		int len = result ? strlen(result) : 0;
		remaining += len;
		printf("Remaining: \"%s\"\n", remaining);
		
		if (result)
			free(result);
		i++;
	}
	
	printf("\n%s%s%s\n", "\033[1m\033[35m", "DEMO COMPLETE", "\033[0m");
	return (0);
}
