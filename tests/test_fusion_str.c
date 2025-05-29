/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   test_fusion_str.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hasaliho                                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/20 18:37:51 by hasaliho          #+#    #+#             */
/*   Updated: 2025/05/29 09:01:00 by hasaliho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h" // For perform_fusion, w_malloc, and libft functions via minishell.h
#include <stdio.h>                 // For printf
#include <stdlib.h>                // For free

// Global variable needed by expansion_utils.c
int	g_exit_status = 0;

// Helper function to run a single test case
void run_test(const char *test_name, const char *input_src, char *placeholder, char *value, const char *expected_output) {
    printf("Test: %s\n", test_name);
    if (input_src) printf("  Input Src  : %s\n", input_src); else printf("  Input Src  : NULL\n");
    printf("  Placeholder: %s\n", placeholder ? placeholder : "NULL");
    printf("  Value      : %s\n", value ? value : "NULL");
    if (expected_output) printf("  Expected   : %s\n", expected_output); else printf("  Expected   : NULL\n");

    char *src_copy = NULL;
    char *placeholder_copy = NULL;
    char *value_copy = NULL;

    // Create copies of all inputs since perform_fusion will free them
    if (input_src) {
        src_copy = ft_strdup(input_src);
        if (!src_copy) {
            printf("  Error      : ft_strdup failed for src_copy\n");
            printf("  Status     : ERROR IN TEST SETUP\n\n");
            return;
        }
    }

    if (placeholder) {
        placeholder_copy = ft_strdup(placeholder);
        if (!placeholder_copy) {
            printf("  Error      : ft_strdup failed for placeholder_copy\n");
            printf("  Status     : ERROR IN TEST SETUP\n\n");
            if (src_copy) free(src_copy);
            return;
        }
    }

    if (value) {
        value_copy = ft_strdup(value);
        if (!value_copy) {
            printf("  Error      : ft_strdup failed for value_copy\n");
            printf("  Status     : ERROR IN TEST SETUP\n\n");
            if (src_copy) free(src_copy);
            if (placeholder_copy) free(placeholder_copy);
            return;
        }
    }

    // Note: perform_fusion will automatically free src_copy, placeholder_copy, and value_copy
    char *result = perform_fusion(src_copy, placeholder_copy, value_copy);
    remove_quotes(&result);

    if (result == NULL && expected_output == NULL) {
        printf("  Result     : NULL (as expected)\n");
        printf("  Status     : PASS\n\n");
    } else if (result == NULL && expected_output != NULL) {
        printf("  Result     : NULL (FAIL - expected %s)\n", expected_output);
        printf("  Status     : FAIL\n\n");
    } else if (result != NULL && expected_output == NULL) {
        printf("  Result     : %s (FAIL - expected NULL)\n", result);
        printf("  Status     : FAIL\n\n");
    } else if (ft_strlen(result) == ft_strlen(expected_output) && ft_strncmp(result, expected_output, ft_strlen(expected_output)) == 0) {
        printf("  Result     : %s\n", result);
        printf("  Status     : PASS\n\n");
    } else {
        printf("  Result     : %s\n", result);
        printf("  Status     : FAIL\n\n");
    }

    free(result);       // Memory from w_malloc via perform_fusion
    // Note: src_copy, placeholder_copy, and value_copy are already freed by perform_fusion
}

int main() {
    printf("--- Starting perform_fusion tests ---\n");

    // Category 1: Standard $VAR replacement (testing fusion logic)
    run_test("C1.1: Basic $VAR", "hello $VAR world", "VAR", "test", "hello test world");
    run_test("C1.2: $VAR at start", "$VAR world", "VAR", "test", "test world");
    run_test("C1.3: $VAR at end", "hello $VAR", "VAR", "test", "hello test");
    run_test("C1.4: $VAR with empty value", "hello $VAR world", "VAR", "", "hello  world");
    run_test("C1.5: Only $VAR", "$VAR", "VAR", "test", "test");

    // Category 2: Placeholder not found
    run_test("C2.1: Placeholder not in string", "hello world", "NONEXISTENT", "test", "hello world");
    
    // Category 3: Behavior without preceding '$' (tests how fusion behaves if placeholder is found)
    // If src="abcHOMEdef", placeholder="HOME", value="X", fusion_str's fusion logic
    // would cause 'c' to be overwritten. Expected: "abcXdef"
    run_test("C3.1: No dollar, placeholder in middle", "abcHOMEdef", "HOME", "X", "abcXdef");

    // Category 4: Multiple occurrences (current fusion_str likely replaces first only)
    run_test("C4.1: Multiple $VAR (first only)", "$VAR $VAR", "VAR", "val", "val $VAR");

    // Category 5: Edge cases that might cause issues
    printf("\n--- Potentially problematic test cases for perform_fusion ---\n");
    run_test("C5.1: Src is NULL (should return NULL)", NULL, "VAR", "test", NULL);
    run_test("C5.2: Placeholder is NULL (should return NULL)", "abc", NULL, "test", NULL);
    run_test("C5.3: Value is NULL (should return NULL)", "$VAR", "VAR", NULL, NULL);
    run_test("C5.4: Empty src string", "", "VAR", "test", "");
    run_test("C5.5: Empty placeholder string", "hello", "", "test", "hello");
    run_test("C5.6: Src is exactly placeholder (no $)", "HOME", "HOME", "X", "X");
    run_test("C5.7: Placeholder at very start (no $)", "HOMEdef", "HOME", "X", "Xdef");

    // Category 6: Quoting behavior
    // No expansion in single quotes (but it will still expand, thats not a problem the check for expanding and what is the placeholder is determined before we use perform_fusion)
    run_test("C6.1: $VAR in single quotes (no expansion)",  "'hello $VAR'", "VAR", "test",  "hello test");
    run_test("C6.2: $VAR in single quotes, only $VAR",      "'$VAR'",      "VAR", "test",  "test");
    run_test("C6.3: $VAR in single quotes, mixed",           "foo '$VAR' bar", "VAR", "test",  "foo test bar");
    // Expansion in double quotes, quotes removed
    run_test("C6.4: $VAR in double quotes (expansion, quotes removed)",  "\"hello $VAR\"", "VAR", "test",  "hello test");
    run_test("C6.5: $VAR in double quotes, only $VAR",                "\"$VAR\"",      "VAR", "test",  "test");
    run_test("C6.6: $VAR in double quotes, mixed",                    "foo \"$VAR\" bar", "VAR", "test",  "foo test bar");

    printf("\n--- Finished perform_fusion tests ---\n");
    printf("NOTE: perform_fusion automatically frees all input parameters (str, placeholder, expanded_value)\n");
    printf("      and handles NULL input validation by returning NULL and cleaning up any non-NULL inputs.\n");
    printf("      This test suite creates copies of test data to account for this automatic cleanup behavior.\n");

    return 0;
}
