/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   test_fusion_str.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hasaliho                                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/20 18:37:51 by hasaliho          #+#    #+#             */
/*   Updated: 2025/05/21 16:09:11 by hasaliho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h" // For fusion_str, w_malloc, and libft functions via minishell.h
#include <stdio.h>                 // For printf
#include <stdlib.h>                // For free

// Helper function to run a single test case
void run_test(const char *test_name, const char *input_src, char *placeholder, char *value, const char *expected_output) {
    printf("Test: %s\n", test_name);
    if (input_src) printf("  Input Src  : %s\n", input_src); else printf("  Input Src  : NULL\n");
    printf("  Placeholder: %s\n", placeholder ? placeholder : "NULL");
    printf("  Value      : %s\n", value ? value : "NULL");
    if (expected_output) printf("  Expected   : %s\n", expected_output); else printf("  Expected   : NULL\n");

    char *src_copy = NULL;
    if (input_src) {
        src_copy = ft_strdup(input_src);
        if (!src_copy) {
            printf("  Error      : ft_strdup failed for src_copy\n");
            printf("  Status     : ERROR IN TEST SETUP\n\n");
            return;
        }
    }

    // Note: The current fusion_str will likely crash if src_copy is NULL,
    // or if placeholder or value is NULL and ft_strlen is called on them.
    // These tests are designed to check the behavior of *your* specific function.
    char *result = fusion_str(src_copy, placeholder, value);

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
	
    free(result);       // Memory from w_malloc via fusion_str
    if (src_copy) free(src_copy);     // Memory from ft_strdup
}

int main() {
    printf("--- Starting fusion_str tests ---\n");

    // Category 1: Standard $VAR replacement (testing fusion-- logic)
    run_test("C1.1: Basic $VAR", "hello $VAR world", "VAR", "test", "hello test world");
    run_test("C1.2: $VAR at start", "$VAR world", "VAR", "test", "test world");
    run_test("C1.3: $VAR at end", "hello $VAR", "VAR", "test", "hello test");
    run_test("C1.4: $VAR with empty value", "hello $VAR world", "VAR", "", "hello  world");
    run_test("C1.5: Only $VAR", "$VAR", "VAR", "test", "test");

    // Category 2: Placeholder not found
    run_test("C2.1: Placeholder not in string", "hello world", "NONEXISTENT", "test", "hello world");
    
    // Category 3: Behavior without preceding '$' (tests how fusion-- behaves if placeholder is found)
    // If src="abcHOMEdef", placeholder="HOME", value="X", current fusion_str's fusion--
    // would cause 'c' to be overwritten. Expected: "abXdef"
    run_test("C3.1: No dollar, placeholder in middle", "abcHOMEdef", "HOME", "X", "abcXdef");

    // Category 4: Multiple occurrences (current fusion_str likely replaces first only)
    run_test("C4.1: Multiple $VAR (first only)", "$VAR $VAR", "VAR", "val", "val $VAR");

    // Category 5: Edge cases that might crash the current fusion_str
    // These tests are important to identify robustness issues.
    printf("\n--- Potentially problematic test cases for current fusion_str ---\n");
    run_test("C5.1: Src is NULL (potential crash)", NULL, "VAR", "test", NULL);
    run_test("C5.2: Placeholder is NULL (potential crash)", "abc", NULL, "test", "abc"); // Expected if ft_strlen(NULL) is avoided and placeholder not found
    run_test("C5.3: Value is NULL (potential crash)", "$VAR", "VAR", NULL, ""); // Expected if ft_strlen(NULL) is avoided and value is treated as empty
    run_test("C5.4: Empty src string", "", "VAR", "test", ""); // Placeholder "VAR" not found in ""
    run_test("C5.5: Empty placeholder string (potential crash/misbehavior)", "hello", "", "test", "hello"); // Behavior depends on ft_strnstr(src, "", len) and fusion--
    run_test("C5.6: Src is exactly placeholder (no $ - potential crash with fusion--)", "HOME", "HOME", "X", "X");
    run_test("C5.7: Placeholder at very start (no $ - potential crash with fusion--)", "HOMEdef", "HOME", "X", "Xdef");


    // Category 6: Quoting behavior
    // No expansion in single quotes
    run_test("C6.1: $VAR in single quotes (no expansion)",  "'hello $VAR'", "VAR", "test",  "hello $VAR");
    run_test("C6.2: $VAR in single quotes, only $VAR",      "'$VAR'",      "VAR", "test",  "$VAR");
    run_test("C6.3: $VAR in single quotes, mixed",           "foo '$VAR' bar", "VAR", "test",  "foo $VAR bar");
    // Expansion in double quotes, quotes removed
    run_test("C6.4: $VAR in double quotes (expansion, quotes removed)",  "\"hello $VAR\"", "VAR", "test",  "hello test");
    run_test("C6.5: $VAR in double quotes, only $VAR",                "\"$VAR\"",      "VAR", "test",  "test");
    run_test("C6.6: $VAR in double quotes, mixed",                    "foo \"$VAR\" bar", "VAR", "test",  "foo test bar");


    printf("\n--- Finished fusion_str tests ---\n");
    printf("NOTE: Some tests in Category 5 are designed to check behavior with NULL inputs or boundary conditions\n");
    printf("      that might cause issues (like crashes or memory corruption) in the current fusion_str implementation.\n");
    printf("      A robust fusion_str should handle these gracefully.\n");

    return 0;
}
