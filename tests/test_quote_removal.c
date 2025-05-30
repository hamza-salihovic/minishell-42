#include "../includes/minishell.h"

static void test_remove_quotes(const char *test_name, const char *input)
{
	char *str;

	printf("\n%s=== Test Case: %s ===%s\n", "\033[33m", test_name, "\033[0m");
	str = ft_strdup(input);
	printf("Input: %s\n", str);
	remove_quotes(&str);
	printf("Output: %s\n", str);
	free(str);
}

int main(void)
{
	// Test with standard mixed quotes
	test_remove_quotes("Standard mixed quotes", "Hello, \"how are you? \'\'I am good\"");
	
	// Test with no quotes
	test_remove_quotes("No quotes", "Hello, this is a test without quotes");
	
	// Test with only double quotes
	test_remove_quotes("Only double quotes", "\"This is a test with only double quotes\"");
	
	// Test with only single quotes
	test_remove_quotes("Only single quotes", "\'This is a test with only single quotes\'");
	
	// Test with alternating quotes
	test_remove_quotes("Alternating quotes", "\"\'\"\'\"\'This has alternating quotes\"\'\"\'\"\'");
	
	// Test with quotes in the middle
	test_remove_quotes("Quotes in the middle", "This has \"quotes\" in the middle");
	
	// Test with quotes at the beginning
	test_remove_quotes("Quotes at beginning", "\"Quoted text\" followed by unquoted");
	
	// Test with quotes at the end
	test_remove_quotes("Quotes at end", "Unquoted text followed by \"quoted text\"");
	
	// Test with escaped quotes inside quotes
	test_remove_quotes("Escaped quotes", "\"This has \\\"escaped\\\" quotes\"");
	
	// Test with multiple consecutive quotes
	test_remove_quotes("Consecutive quotes", "\"\"\"Triple double quotes\"\"\" and \'\'\'Triple single quotes\'\'\'");
	
	// Test with empty string
	test_remove_quotes("Empty string", "");
	
	// Test with only quotes
	test_remove_quotes("Only quote characters", "\"\'\"\'\"\'");
	
	// Test with nested quotes
	test_remove_quotes("Nested quotes", "\"This is an outer quote with \'inner quote\'\"");
	
	// Test with mixed quotes and spaces
	test_remove_quotes("Mixed quotes and spaces", " \" This has spaces \" \' and more spaces \' ");
	
	// Test with quotes and special characters
	test_remove_quotes("Quotes with special chars", "\"!@#$%^&*()\" and \'1234567890\'");
	
	return (0);
}