#include "../includes/minishell.h"

static void test_remove_quotes(const char *input)
{
	char	*str;
	char	*bash_cmd;
	char	*escaped_input;
	int		i;
	int		j;

	str = ft_strdup(input);
	printf("\n%sInput: %s%s\n\n", "\033[33m", str, "\033[0m");
	remove_quotes(&str);
	printf("Mini Output: %s\n", str);
	
	// Create escaped version for bash command
	escaped_input = malloc(strlen(input) * 2 + 1);
	i = 0;
	j = 0;
	while (input[i])
	{
		if (input[i] == '\\' || input[i] == '$' || input[i] == '`')
		{
			escaped_input[j++] = '\\';
		}
		escaped_input[j++] = input[i++];
	}
	escaped_input[j] = '\0';
	
	// Create bash command to show expected output
	bash_cmd = malloc(strlen(escaped_input) + 50);
	sprintf(bash_cmd, "echo %s", escaped_input);
	printf("Bash Output: ");
	fflush(stdout);
	system(bash_cmd);
	
	free(str);
	free(bash_cmd);
	free(escaped_input);
}

int main(void)
{
	// Test with standard mixed quotes
	test_remove_quotes("Hello, \"how are you? \'\'I am good\"");
	
	// Test with no quotes
	test_remove_quotes("Hello, this is a test without quotes");
	
	// Test with only double quotes
	test_remove_quotes("\"This is a test with only double quotes\"");
	
	// Test with only single quotes
	test_remove_quotes("\'This is a test with only single quotes\'");
	
	// Test with alternating quotes
	test_remove_quotes("\"\'\"\'\"\'This has alternating quotes\"\'\"\'\"\'");
	
	// Test with quotes in the middle
	test_remove_quotes("This has \"quotes\" in the middle");
	
	// Test with quotes at the beginning
	test_remove_quotes("\"Quoted text\" followed by unquoted");
	
	// Test with quotes at the end
	test_remove_quotes("Unquoted text followed by \"quoted text\"");
	
	// Test with escaped quotes inside quotes
	test_remove_quotes("\"This has \\\"escaped\\\" quotes\"");
	
	// Test with multiple consecutive quotes
	test_remove_quotes("\"\"\"Triple double quotes\"\"\" and \'\'\'Triple single quotes\'\'\'");
	
	// Test with empty string
	test_remove_quotes("");
	
	// Test with only quotes
	test_remove_quotes("\"\'\"\'\"\'");
	
	// Test with nested quotes
	test_remove_quotes("\"This is an outer quote with \'inner quote\'\"");
	
	// Test with mixed quotes and spaces
	test_remove_quotes(" \" This has spaces \" \' and more spaces \' ");
	
	// Test with quotes and special characters
	test_remove_quotes("\"!@#$%^&*()\" and \'1234567890\'");

	// Test with environment variable patterns
	test_remove_quotes("\"$USER is logged in\" and \'$HOME directory\'");

	// Test with command substitution patterns
	test_remove_quotes("\"$(date)\" and \'`whoami`\'");

	// Test with single character quotes
	test_remove_quotes("\"a\" \'b\' \"c\" \'d\'");

	// Test with quotes around whitespace
	test_remove_quotes("\" \" and \'\t\' and \"\n\"");

	// Test with multiple quote pairs scattered
	test_remove_quotes("start \"first\" middle \'second\' \"third\" end \'fourth\'");

	// Test with quotes and backslashes
	test_remove_quotes("\"This has \\\\ backslashes\" and \'More \\\\ here\'");

	// Test with quotes and paths
	test_remove_quotes("\"/home/user/file.txt\" and \'/usr/bin/program\'");

	// Test with quotes and wildcards
	test_remove_quotes("\"*.txt\" and \'file?.log\'");

	// Test with very nested quotes
	test_remove_quotes("\"outer \'inner \"deep\"\' outer\"");

	// Test with alternating nested quotes
	test_remove_quotes("\'outer \"inner \'deep\'\' outer");

	// Test with quotes and pipe symbols
	test_remove_quotes("\"cmd1 | cmd2\" and \'cmd3 | cmd4\'");

	// Test with quotes and redirection symbols
	test_remove_quotes("\"input > output\" and \'cmd < file\'");

	// Test with quotes and semicolons
	test_remove_quotes("\"cmd1; cmd2\" and \'cmd3; cmd4\'");

	// Test with quotes and ampersands
	test_remove_quotes("\"cmd1 && cmd2\" and \'cmd3 || cmd4\'");

	// Test with empty quoted strings mixed with content
	test_remove_quotes("\"\" content \"\" more \'\'");

	// Test with quotes and numbers
	test_remove_quotes("\"123.45\" and \'67890\'");

	// Test with quotes and underscores
	test_remove_quotes("\"var_name\" and \'another_var\'");

	// Test with quotes and hyphens
	test_remove_quotes("\"--option\" and \'-flag\'");

	// Test with very long quoted string
	test_remove_quotes("\"This is a very long string that contains many words and should test how the quote removal handles longer inputs with various characters and spaces\"");

	// Test with multiple escape sequences
	test_remove_quotes("\"\\n\\t\\r\\\\\" and \'\\\'escaped\\\'\'");

	// Test with quotes and equal signs
	test_remove_quotes("\"VAR=value\" and \'PATH=/usr/bin\'");

	// Test with quotes around operators
	test_remove_quotes("\"+\" \'-\' \"*\" \'/\' \"%\"");

	// Test with quotes and brackets
	test_remove_quotes("\"[test]\" and \'(group)\'");

	// Test with quotes and braces
	test_remove_quotes("\"{expansion}\" and \'${variable}\'");

	// Test with alternating quote types in sequence
	test_remove_quotes("\"a\"\'b\'\"c\"\'d\'\"e\"\'f\'");

	// Test with quotes separated by single spaces
	test_remove_quotes("\"word1\" \"word2\" \'word3\' \'word4\'");

	// Test with quotes and dots
	test_remove_quotes("\"file.ext\" and \'script.sh\'");

	// Test with quotes and colons
	test_remove_quotes("\"key:value\" and \'user:group\'");

	// Test with just quotes
	test_remove_quotes("\"\" and \'\'");

	// Test with just quotes and spaces in them
	test_remove_quotes("\"    \" and \'    \'");
	return (0);
}
