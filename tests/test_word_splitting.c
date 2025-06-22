#include "../includes/minishell.h"

// Global variable needed by some utility functions
int g_exit_status = 0;

// Test helper functions
static void print_test_header(const char *test_name)
{
	printf("\n%s=== %s ===%s\n", "\033[36m", test_name, "\033[0m");
}

static void print_test_case(const char *input, const char *expected, const char *actual)
{
	printf("Input:    \"%s\"\n", input);
	printf("Expected: \"%s\"\n", expected ? expected : "(null)");
	printf("Actual:   \"%s\"\n", actual ? actual : "(null)");
	
	if ((expected == NULL && actual == NULL) || 
		(expected != NULL && actual != NULL && strcmp(expected, actual) == 0))
	{
		printf("%s✓ PASS%s\n", "\033[32m", "\033[0m");
	}
	else
	{
		printf("%s✗ FAIL%s\n", "\033[31m", "\033[0m");
	}
	printf("\n");
}

static void test_extract_str_basic(void)
{
	print_test_header("Basic String Extraction");
	
	char *result;
	
	// Test 1: Simple word without quotes
	char input1[] = "hello world";
	result = extract_str_for_split(input1);
	print_test_case(input1, "hello", result);
	free(result);
	
	// Test 2: Word with leading spaces
	char input2[] = "   hello world";
	result = extract_str_for_split(input2);
	print_test_case(input2, "hello", result);
	free(result);
	
	// Test 3: Single word without spaces
	char input3[] = "hello";
	result = extract_str_for_split(input3);
	print_test_case(input3, "hello", result);
	free(result);
	
	// Test 4: Empty string
	char input4[] = "";
	result = extract_str_for_split(input4);
	print_test_case(input4, "", result);
	free(result);
	
	// Test 5: Only spaces
	char input5[] = "   ";
	result = extract_str_for_split(input5);
	print_test_case(input5, "", result);
	free(result);
}

static void test_extract_str_quoted(void)
{
	print_test_header("Quoted String Extraction");
	
	char *result;
	
	// Test 1: Single quoted string with space
	char input1[] = "'hello world' next";
	result = extract_str_for_split(input1);
	print_test_case(input1, "'hello world'", result);
	free(result);
	
	// Test 2: Double quoted string with space
	char input2[] = "\"hello world\" next";
	result = extract_str_for_split(input2);
	print_test_case(input2, "\"hello world\"", result);
	free(result);
	
	// Test 3: Mixed quotes
	char input3[] = "\"hello 'inner' world\" next";
	result = extract_str_for_split(input3);
	print_test_case(input3, "\"hello 'inner' world\"", result);
	free(result);
	
	// Test 4: Nested quotes
	char input4[] = "'hello \"inner\" world' next";
	result = extract_str_for_split(input4);
	print_test_case(input4, "'hello \"inner\" world'", result);
	free(result);
	
	// Test 5: Quote at end
	char input5[] = "hello'world test'";
	result = extract_str_for_split(input5);
	print_test_case(input5, "hello'world test'", result);
	free(result);
}

static void test_extract_str_edge_cases(void)
{
	print_test_header("Edge Cases");
	
	char *result;
	
	// Test 1: Only quoted content
	char input1[] = "'hello world'";
	result = extract_str_for_split(input1);
	print_test_case(input1, "'hello world'", result);
	free(result);
	
	// Test 2: Unclosed quote
	char input2[] = "'hello world";
	result = extract_str_for_split(input2);
	print_test_case(input2, "'hello world", result);
	free(result);
	
	// Test 3: Empty quotes
	char input3[] = "'' next";
	result = extract_str_for_split(input3);
	print_test_case(input3, "''", result);
	free(result);
	
	// Test 4: Multiple spaces between words
	char input4[] = "hello     world";
	result = extract_str_for_split(input4);
	print_test_case(input4, "hello", result);
	free(result);
	
	// Test 5: Special characters
	char input5[] = "hello@world#test next";
	result = extract_str_for_split(input5);
	print_test_case(input5, "hello@world#test", result);
	free(result);
}

static void test_extract_str_complex(void)
{
	print_test_header("Complex Cases");
	
	char *result;
	
	// Test 1: Mixed quoted and unquoted
	char input1[] = "hello'world test'more end";
	result = extract_str_for_split(input1);
	print_test_case(input1, "hello'world test'more", result);
	free(result);
	
	// Test 2: Leading spaces with quotes
	char input2[] = "   'hello world' next";
	result = extract_str_for_split(input2);
	print_test_case(input2, "'hello world'", result);
	free(result);
	
	// Test 3: Quote followed by unquoted
	char input3[] = "'hello'world next";
	result = extract_str_for_split(input3);
	print_test_case(input3, "'hello'world", result);
	free(result);
	
	// Test 4: Multiple quote pairs
	char input4[] = "'hello' \"world\" next";
	result = extract_str_for_split(input4);
	print_test_case(input4, "'hello'", result);
	free(result);
}

int main(void)
{
	printf("%s%s%s\n", "\033[1m\033[35m", "TESTING extract_str_for_split FUNCTION", "\033[0m");
	printf("%s%s%s\n", "\033[33m", "===========================================", "\033[0m");
	
	test_extract_str_basic();
	test_extract_str_quoted();
	test_extract_str_edge_cases();
	test_extract_str_complex();
	
	printf("%s%s%s\n", "\033[1m\033[35m", "TESTING COMPLETE", "\033[0m");
	printf("%s%s%s\n", "\033[33m", "================", "\033[0m");
	
	return (0);
}
