\
#include "../includes/minishell.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

int g_exit_status = 0;
// Assume t_token_type enum includes:
// TOKEN_WORD, TOKEN_PIPE, TOKEN_REDIR_IN, TOKEN_REDIR_OUT, 
// TOKEN_REDIR_APPEND, TOKEN_REDIR_HEREDOC, TOKEN_EOF
// Assume t_command and t_redir structures are fully defined via minishell.h
// For example:
/*
typedef struct s_redir {
    char            *filename;
    t_token_type    type;
    struct s_redir  *next;
} t_redir;

typedef struct s_command {
    char                **args;
    t_redir             *redirects;
    struct s_command    *next;
    // Other fields like char *path, int in_fd, int out_fd might exist
    // but are not directly tested for expansion effects here beyond args/redirects.
} t_command;
*/

// Forward declarations for functions that might be needed from elsewhere if not in headers
// extern t_token *parse_input_to_tokens(const char *input); // From tokenizer.c
// extern bool validate_syntax(t_token **tokens); // From validate_syntax_token.c
// extern t_command *create_commandlst(t_token **tokens); // From command_parser.c
// extern void expander_loop(t_command *commands, const char **env); // From expansion.c
// extern void free_token_list(t_token **token_list); // From token_lst_cleanup.c
// extern char *ft_strdup(const char *s1); // From libft
// extern void free_commands(t_command *cmd_list); // Expected from cleanup_utils.c or similar

// --- Helper Functions ---

// Helper function to get a string representation of t_token_type for redirects
static const char* get_redir_type_string(t_token_type type) {
    switch (type) {
        case TOKEN_REDIR_IN: return "Input Redirection (<)";
        case TOKEN_REDIR_OUT: return "Output Redirection (>)";
        case TOKEN_REDIR_APPEND: return "Append Output Redirection (>>)";
        case TOKEN_REDIR_HEREDOC: return "Heredoc (<<)";
        default: return "Unknown/Invalid Redirect Type";
    }
}

static void free_redir_list_test(t_redir *redir_list) {
    t_redir *current_redir, *next_redir;
    current_redir = redir_list;
    while (current_redir) {
        next_redir = current_redir->next;
        if (current_redir->filename) { // Filename might be NULL
            free(current_redir->filename);
        }
        free(current_redir);
        current_redir = next_redir;
    }
}

static void free_command_list_test(t_command *cmd_list) {
    t_command *current_cmd, *next_cmd;
    current_cmd = cmd_list;
    while (current_cmd) {
        next_cmd = current_cmd->next;
        if (current_cmd->args) {
            for (int i = 0; current_cmd->args[i]; i++) {
                free(current_cmd->args[i]);
            }
            free(current_cmd->args);
        }
        if (current_cmd->redirects) {
            free_redir_list_test(current_cmd->redirects);
        }
        free(current_cmd);
        current_cmd = next_cmd;
    }
}

static void print_command_details(t_command *cmd, int cmd_num) {
    printf("\n----------------------------------------\n");
    printf("|          COMMAND %-2d DETAILS          |\n", cmd_num);
    printf("----------------------------------------\n");

    if (!cmd) {
        printf("| Command: (null)                      |\n");
        printf("----------------------------------------\n");
        return;
    }

    // Print Arguments
    printf("| Arguments:                           |\n");
    if (cmd->args && cmd->args[0]) {
        for (int i = 0; cmd->args[i]; i++) {
            printf("|   - Arg %-2d: [%-20s]   |\n", i, cmd->args[i]);
        }
    } else {
        printf("|   (No arguments)                     |\n");
    }
    printf("|--------------------------------------|\n");

    // Print Redirects
    printf("| Redirects:                           |\n");
    t_redir *redir = cmd->redirects;
    int redir_idx = 0;
    if (!redir) {
        printf("|   (No redirects)                     |\n");
    } else {
        while (redir) {
            printf("|   - Redirect %-2d:                     |\n", redir_idx);
            printf("|     Filename: [%-20s] |\n", redir->filename ? redir->filename : "(null)");
            printf("|     Type:     %-20s |\n", get_redir_type_string(redir->type));
            redir_idx++;
            redir = redir->next;
            if (redir) {
                 printf("|   .................................. |\n"); // Separator for multiple redirects
            }
        }
    }
    printf("----------------------------------------\n\n");
}

// --- Test Case Definition ---

// New struct for expected redirection details
typedef struct {
    char *filename;
    t_token_type type;
} ExpectedRedir;

// Modified ExpectedCommand struct
typedef struct {
    char **args; // NULL-terminated array
    ExpectedRedir *expected_redirs; // Array of expected redirects
    int num_expected_redirs; // Number of expected redirects
} ExpectedCommand;

typedef struct {
    const char *test_name;
    const char *input_str;
    const char **env; // NULL-terminated array of "KEY=VALUE" strings
    ExpectedCommand *expected_cmds; // Array of expected commands
    int num_expected_cmds;
} TestCase;


// --- Test Execution ---

static bool compare_results(t_command *cmd_list, const TestCase *tc) {
    t_command *current_cmd = cmd_list;
    bool all_match = true;

    for (int i = 0; i < tc->num_expected_cmds; i++) {
        if (!current_cmd) {
            printf("      FAIL: Expected command %d, but found no more commands.\n", i);
            all_match = false;
            break;
        }
        ExpectedCommand expected = tc->expected_cmds[i];

        // Compare args
        if (expected.args) {
            for (int j = 0; ; j++) {
                if (expected.args[j] == NULL && (current_cmd->args == NULL || current_cmd->args[j] == NULL)) {
                    break; // Both ended, args match so far for this command
                }
                if (expected.args[j] == NULL || current_cmd->args == NULL || current_cmd->args[j] == NULL) {
                    printf("      FAIL (Cmd %d Arg %d): Arg list length mismatch. Expected %s, Got %s\n",
                           i, j, expected.args[j] ? expected.args[j] : "NULL", 
                           (current_cmd->args && current_cmd->args[j]) ? current_cmd->args[j] : "NULL");
                    all_match = false;
                    break;
                }
                if (strcmp(expected.args[j], current_cmd->args[j]) != 0) {
                    printf("      FAIL (Cmd %d Arg %d): Expected [%s], Got [%s]\n",
                           i, j, expected.args[j], current_cmd->args[j]);
                    all_match = false;
                    break;
                }
            }
        } else if (current_cmd->args && current_cmd->args[0] != NULL) {
             printf("      FAIL (Cmd %d Args): Expected NULL args, Got non-empty args list.\n", i);
             all_match = false;
        }
        if (!all_match) break;

        // Compare redirections
        t_redir *current_redir_node = current_cmd->redirects;
        if (expected.num_expected_redirs > 0) {
            for (int k = 0; k < expected.num_expected_redirs; k++) {
                ExpectedRedir expected_r = expected.expected_redirs[k];
                if (!current_redir_node) {
                    printf("      FAIL (Cmd %d Redir %d): Expected redirect (Filename: %s, Type: %s), but found no more actual redirects.\n",
                           i, k, expected_r.filename, get_redir_type_string(expected_r.type));
                    all_match = false;
                    break;
                }

                if (expected_r.filename) {
                    if (!current_redir_node->filename || strcmp(expected_r.filename, current_redir_node->filename) != 0) {
                        printf("      FAIL (Cmd %d Redir %d Filename): Expected [%s], Got [%s]\n",
                               i, k, expected_r.filename, current_redir_node->filename ? current_redir_node->filename : "NULL");
                        all_match = false;
                    }
                } else if (current_redir_node->filename != NULL) {
                     printf("      FAIL (Cmd %d Redir %d Filename): Expected NULL filename, Got [%s]\n",
                               i, k, current_redir_node->filename);
                    all_match = false;
                }

                if (current_redir_node->type != expected_r.type) {
                    printf("      FAIL (Cmd %d Redir %d Type): Expected type %s, Got type %s\n",
                           i, k, get_redir_type_string(expected_r.type), get_redir_type_string(current_redir_node->type));
                    all_match = false;
                }
                if (!all_match) break;
                current_redir_node = current_redir_node->next;
            }
            if (all_match && current_redir_node != NULL) { // Still actual redirects left
                printf("      FAIL (Cmd %d Redirs): Expected %d redirects, but found more.\n", i, expected.num_expected_redirs);
                all_match = false;
            }
        } else { // Not expecting any redirects for this command
            if (current_cmd->redirects) { // but found some
                printf("      FAIL (Cmd %d Redirs): Expected no redirects, but found at least one (Filename: %s, Type: %s)\n",
                       i, current_cmd->redirects->filename ? current_cmd->redirects->filename : "NULL", get_redir_type_string(current_cmd->redirects->type));
                all_match = false;
            }
        }
        if (!all_match) break;
        current_cmd = current_cmd->next;
    }

    if (all_match && current_cmd != NULL) {
        printf("      FAIL: Expected %d commands, but found more.\n", tc->num_expected_cmds);
        all_match = false;
    }
    
    if (tc->num_expected_cmds == 0 && cmd_list != NULL) {
        printf("      FAIL: Expected 0 commands, but got some.\n");
        all_match = false;
    }


    return all_match;
}


// --- Main Test Runner ---
int main(void) {
    // Define Test Cases
    const char *env1[] = {"USER=testuser", "HOME=/home/testuser", "VAR=some value", NULL};
    const char *env_empty[] = {NULL};

    const char *env_expansion_adv[] = {
        "A=$B", 
        "B=final_value", 
        "EMPTY_VAR=", 
        "WITH_SPACES=word1 word2",
        "FIRST=one",
        "SECOND=two",
        "ADJACENT_VAR=text",
        "PREPIPE_CMD=cmd_one",
        "POSTPIPE_ARG=arg_alpha",
        "REDIR_FNAME=redir_file.txt",
        "HD_DELIM_VAR=DELIMITER_VAL",
        "USER=testuser", // Common variable
        NULL
    };

    const char *env_quotes[] = {
        "USER=test",
        "HOST=machine",
        "FILE=data",
        "EMPTY_VAR=",
        "QUOTED_CONTENT=inner quotes",
        NULL
    };

    ExpectedCommand expected_cmds_tc1[] = {
        { (char *[]){"echo", "hello", "world", NULL}, NULL, 0 }
    };
    ExpectedCommand expected_cmds_tc2[] = {
        { (char *[]){"echo", "testuser", "greeting", NULL}, NULL, 0 }
    };
    ExpectedCommand expected_cmds_tc3[] = {
        { (char *[]){"echo", "some value", "$VAR", NULL}, NULL, 0 }
    };
    // Assuming tokenizer produces "some value" from "$VAR" (if VAR is "some value")
    // and "$VAR" from \'$VAR\' (literal dollar var)
    // and expander_loop expands the first, and remove_quotes cleans the second.
    // This test case assumes that single quotes protect from expansion, and then quotes are removed.
    // If `is_dollar` is naive, `'$VAR'` might be seen as a variable.
    // If tokenizer gives `$VAR` for `'$VAR'`, then `expand` is called.
    // If `expand` doesn't find `VAR` (because it's literally `$VAR`), it might return `$VAR`.
    // Then `remove_quotes` on `$VAR` (if it had quotes) would yield `$VAR`.
    // This behavior depends heavily on `is_dollar`, `expand`, and `remove_quotes` interaction with tokenizer output.
    // For `'$USER'` where USER=testuser, if token is `$USER`, expand gives `testuser`.
    // If token is `'$USER'`, and `is_dollar` is true, `expand` might fail or return `'$USER'`.
    // Let's assume `remove_quotes` is robust.
    // If input `echo '$VAR'`, token value is `$VAR`. `is_dollar` true. `expand` called on `$VAR`.
    // If `expand` for `'$VAR'` (literal) returns `'$VAR'`, then `remove_quotes` makes it `$VAR`.
    // This matches the behavior of `bash -c 'export VAR=content; echo "$VAR" \'$VAR\''` -> `content $VAR`

    ExpectedCommand expected_cmds_tc5[] = {
        { (char *[]){"cat", NULL}, (ExpectedRedir[]){{"$DELIMITER", TOKEN_REDIR_HEREDOC}}, 1 }
    };
    
    ExpectedCommand expected_cmds_tc6[] = {
        { (char *[]){"cmd1", "testuser", NULL}, NULL, 0 },
        { (char *[]){"cmd2", "/home/testuser", NULL}, NULL, 0 }
    };

    // TC11: Nested Variable Expansion
    ExpectedCommand expected_cmds_tc11[] = {
        { (char *[]){"echo", "final_value", NULL}, NULL, 0 }
    };

    // TC13: Undefined Variables
    ExpectedCommand expected_cmds_tc13[] = {
        { (char *[]){"echo", "", "word", "", NULL}, NULL, 0 }
    };

    // TC14: Variable with Spaces (unquoted, assuming no field splitting by expander changing arg count)
    ExpectedCommand expected_cmds_tc14[] = {
        { (char *[]){"echo", "word1 word2", NULL}, NULL, 0 }
    };

    // TC15: Concatenated Variables
    ExpectedCommand expected_cmds_tc15[] = {
        { (char *[]){"echo", "onetwo", NULL}, NULL, 0 }
    };

    // TC17: Variable in Heredoc Delimiter (NO expansion)
    ExpectedCommand expected_cmds_tc17[] = {
        { (char *[]){"cat", NULL}, (ExpectedRedir[]){{"$HD_DELIM_VAR", TOKEN_REDIR_HEREDOC}}, 1 }
    };

    // TC18: Variable in Redirect Filename (Expansion)
    ExpectedCommand expected_cmds_tc18[] = {
        { (char *[]){"ls", NULL}, (ExpectedRedir[]){{"redir_file.txt", TOKEN_REDIR_OUT}}, 1 }
    };
    
    // TC19: Variable as Command Name before Pipe
    ExpectedCommand expected_cmds_tc19[] = {
        { (char *[]){"cmd_one", "arg", NULL}, NULL, 0 },
        { (char *[]){"wc", "-l", NULL}, NULL, 0 }
    };

    // TC20: Variable as Argument after Pipe
    ExpectedCommand expected_cmds_tc20[] = {
        { (char *[]){"ls", "-la", NULL}, NULL, 0 },
        { (char *[]){"grep", "arg_alpha", NULL}, NULL, 0 }
    };

    // TC21: Multiple redirections, mixed order
    ExpectedCommand expected_cmds_tc21[] = {
        { (char *[]){"echo", "hello", NULL}, 
          (ExpectedRedir[]){
              {"out1", TOKEN_REDIR_OUT},
              {"in1", TOKEN_REDIR_IN},
              {"out2", TOKEN_REDIR_OUT},
              {"in2", TOKEN_REDIR_IN}
          }, 4 }
    };

    // TC22: Piped commands with multiple redirections each
    ExpectedCommand expected_cmds_tc22[] = {
        { (char *[]){"cmd1", "arg1", NULL}, 
          (ExpectedRedir[]){
              {"in_a", TOKEN_REDIR_IN},
              {"out_a", TOKEN_REDIR_OUT}
          }, 2 },
        { (char *[]){"cmd2", "arg2", NULL}, 
          (ExpectedRedir[]){
              {"in_b", TOKEN_REDIR_IN},
              {"out_b", TOKEN_REDIR_APPEND}
          }, 2 }
    };

    // TC23: Variable expansion in multiple redirect filenames
    const char *env_multi_redir_vars[] = {"FILE1=output.txt", "FILE2=input.txt", NULL};
    ExpectedCommand expected_cmds_tc23[] = {
        { (char *[]){"echo", "test", NULL}, 
          (ExpectedRedir[]){
              {"output.txt", TOKEN_REDIR_OUT},
              {"input.txt", TOKEN_REDIR_IN}
          }, 2 }
    };

    // --- Quote Handling Test Cases (TC24-TC40) ---

    // TC24: Simple Double Quoted Argument
    ExpectedCommand expected_cmds_tc24[] = {
        { (char *[]){"echo", "hello world", NULL}, NULL, 0 }
    };

    // TC25: Simple Single Quoted Argument
    ExpectedCommand expected_cmds_tc25[] = {
        { (char *[]){"echo", "hello world", NULL}, NULL, 0 }
    };

    // TC26: Double Quoted Argument with Variable
    ExpectedCommand expected_cmds_tc26[] = {
        { (char *[]){"echo", "user is test", NULL}, NULL, 0 }
    };

    // TC27: Single Quoted Argument with Variable (no expansion)
    ExpectedCommand expected_cmds_tc27[] = {
        { (char *[]){"echo", "user is $USER", NULL}, NULL, 0 }
    };

    // TC28: Mixed Quotes and Variable
    ExpectedCommand expected_cmds_tc28[] = {
        { (char *[]){"echo", "Hello 'test' from machine", NULL}, NULL, 0 }
    };

    // TC29: Quoted Redirect Filename (Double)
    ExpectedCommand expected_cmds_tc29[] = {
        { (char *[]){"ls", NULL}, (ExpectedRedir[]){{"output file.txt", TOKEN_REDIR_OUT}}, 1 }
    };

    // TC30: Quoted Redirect Filename (Single)
    ExpectedCommand expected_cmds_tc30[] = {
        { (char *[]){"cat", NULL}, (ExpectedRedir[]){{"input file.txt", TOKEN_REDIR_IN}}, 1 }
    };

    // TC31: Quoted Redirect Filename with Variable (Double)
    ExpectedCommand expected_cmds_tc31[] = {
        { (char *[]){"ls", NULL}, (ExpectedRedir[]){{"data.txt", TOKEN_REDIR_OUT}}, 1 }
    };

    // TC32: Quoted Redirect Filename with Variable (Single)
    ExpectedCommand expected_cmds_tc32[] = {
        { (char *[]){"ls", NULL}, (ExpectedRedir[]){{"$FILE.txt", TOKEN_REDIR_OUT}}, 1 }
    };

    // TC33: Heredoc with Double Quoted Delimiter (quotes retained in delimiter name)
    ExpectedCommand expected_cmds_tc33[] = {
        { (char *[]){"cat", NULL}, (ExpectedRedir[]){{"\"EOF\"", TOKEN_REDIR_HEREDOC}}, 1 }
    };

    // TC34: Heredoc with Single Quoted Delimiter (quotes retained in delimiter name)
    ExpectedCommand expected_cmds_tc34[] = {
        { (char *[]){"cat", NULL}, (ExpectedRedir[]){{"'EOF'", TOKEN_REDIR_HEREDOC}}, 1 }
    };

    // TC35: Heredoc with Unquoted Delimiter (like TC17, $HD_DELIM_VAR not expanded in delim itself)
    // Re-using expected_cmds_tc17 for this logic if env_expansion_adv is used.
    // If using a different env, a new one would be needed. For simplicity, let's assume
    // the test input will be `cat << $HD_DELIM_VAR` with `env_expansion_adv`.
    // Or, more directly for quote tests: `cat << EOF_NOEXPAND` with no such var in env.
    ExpectedCommand expected_cmds_tc35[] = {
        { (char *[]){"cat", NULL}, (ExpectedRedir[]){{"EOF_NOEXPAND", TOKEN_REDIR_HEREDOC}}, 1 }
    };

    // TC36: Empty string from double quotes
    ExpectedCommand expected_cmds_tc36[] = {
        { (char *[]){"echo", "", NULL}, NULL, 0 }
    };

    // TC37: Empty string from single quotes
    ExpectedCommand expected_cmds_tc37[] = {
        { (char *[]){"echo", "", NULL}, NULL, 0 }
    };

    // TC38: Command with empty string arg and other args
    ExpectedCommand expected_cmds_tc38[] = {
        { (char *[]){"ls", "", "-l", NULL}, NULL, 0 }
    };

    // TC39: Variable expanding to empty string inside quotes - REMOVED as per user request (unsupported ${} syntax)
    /*
    ExpectedCommand expected_cmds_tc39[] = {
        { (char *[]){"echo", "prefixsuffix", NULL}, NULL, 0 }
    };
    */

    // TC40: Unquoted heredoc delimiter that looks like a variable but shouldn't expand if the variable doesn't exist
    ExpectedCommand expected_cmds_tc40[] = {
        { (char *[]){"cat", NULL}, (ExpectedRedir[]){{"UNKNOWN_VAR", TOKEN_REDIR_HEREDOC}}, 1 }
    };

    // TC41: Expand $?
    ExpectedCommand expected_cmds_tc41[] = {
        { (char *[]){"echo", "0", NULL}, NULL, 0 }
    };

    // TC42: Expand $? with other var
    ExpectedCommand expected_cmds_tc42[] = {
        { (char *[]){"echo", "0", "test", NULL}, NULL, 0 }
    };

    // TC43: Expand $? in double quotes
    ExpectedCommand expected_cmds_tc43[] = {
        { (char *[]){"echo", "0 ", NULL}, NULL, 0 } // Added trailing space
    };

    // TC44: Expand $? in single quotes (no expansion)
    ExpectedCommand expected_cmds_tc44[] = {
        { (char *[]){"echo", "$? ", NULL}, NULL, 0 } // Added trailing space
    };

    // TC45: Variable expansion concatenated with text (no space)
    ExpectedCommand expected_cmds_tc45[] = {
        { (char *[]){"echo", "/home/testuserhey", NULL}, NULL, 0 }
    };

    // TC46: Variable expansion with space after
    ExpectedCommand expected_cmds_tc46[] = {
        { (char *[]){"echo", "/home/testuser", "hey", NULL}, NULL, 0 }
    };

    // TC47: Variable expansion concatenated with same variable
    ExpectedCommand expected_cmds_tc47[] = {
        { (char *[]){"echo", "/home/testuser/home/testuser", NULL}, NULL, 0 }
    };

    // TC48: Mixed variable expansion with space
    ExpectedCommand expected_cmds_tc48[] = {
        { (char *[]){"echo", "testuser", "/home/testuser", NULL}, NULL, 0 }
    };

    // TC49: Variable expansion with single quoted variable
    ExpectedCommand expected_cmds_tc49[] = {
        { (char *[]){"echo", "/home/testuser$HOME", NULL}, NULL, 0 }
    };

    TestCase tests[] = {
        { "TC1: Simple echo", "echo hello world", env_empty, expected_cmds_tc1, 1 },
        { "TC2: Echo with var expansion", "echo $USER greeting", env1, expected_cmds_tc2, 1 },
        { "TC3: Echo with expansion and literal var", "echo \"$VAR\" \'$VAR\'", env1, expected_cmds_tc3, 1 },
        { "TC4: Cat with input redirection and expansion", "cat < $HOME/file.txt", env1, 
          (ExpectedCommand[]){{ (char *[]){"cat", NULL}, (ExpectedRedir[]){{"/home/testuser/file.txt", TOKEN_REDIR_IN}}, 1 }}, 1 },
        { "TC5: Heredoc (no filename expansion)", "cat << $DELIMITER", env1, expected_cmds_tc5, 1 },
        { "TC6: Piped commands with expansion", "cmd1 $USER | cmd2 $HOME", env1, expected_cmds_tc6, 2},
        { "TC7: Empty input", "", env_empty, NULL, 0},
        { "TC8: Only spaces", "   ", env_empty, NULL, 0},
        { "TC9: Invalid syntax (pipe at start)", "| echo hi", env_empty, NULL, 0}, // Expect no commands
        { "TC10: Invalid syntax (redir no file)", "echo >", env_empty, NULL, 0}, // Expect no commands
        { "TC11: Nested Expansion", "echo $A", env_expansion_adv, expected_cmds_tc11, 1 },
        { "TC13: Undefined Variables", "echo $UNDEF1 word $UNDEF2", env_expansion_adv, expected_cmds_tc13, 1 },
        { "TC14: Variable with Spaces (unquoted)", "echo $WITH_SPACES", env_expansion_adv, expected_cmds_tc14, 1 },
        { "TC15: Concatenated Variables", "echo $FIRST$SECOND", env_expansion_adv, expected_cmds_tc15, 1 },
        { "TC17: Variable in Heredoc Delimiter (No Expansion)", "cat << $HD_DELIM_VAR", env_expansion_adv, expected_cmds_tc17, 1 },
        { "TC18: Variable in Redirect Filename (Expansion)", "ls > $REDIR_FNAME", env_expansion_adv, expected_cmds_tc18, 1 },
        { "TC19: Variable as Command Name before Pipe", "$PREPIPE_CMD arg | wc -l", env_expansion_adv, expected_cmds_tc19, 2 },
        { "TC20: Variable as Argument after Pipe", "ls -la | grep $POSTPIPE_ARG", env_expansion_adv, expected_cmds_tc20, 2 },
        { "TC21: Multiple Redirections", "echo hello > out1 < in1 > out2 < in2", env_empty, expected_cmds_tc21, 1},
        { "TC22: Pipes with Multiple Redirections", "cmd1 < in_a > out_a arg1 | cmd2 arg2 < in_b >> out_b", env_empty, expected_cmds_tc22, 2},
        { "TC23: Vars in Multiple Redirect Filenames", "echo test > $FILE1 < $FILE2", env_multi_redir_vars, expected_cmds_tc23, 1},

        // Quote handling tests
        { "TC24: Simple Double Quoted Arg", "echo \"hello world\"", env_empty, expected_cmds_tc24, 1 },
        { "TC25: Simple Single Quoted Arg", "echo \'hello world\'", env_empty, expected_cmds_tc25, 1 },
        { "TC26: Double Quoted Arg with Var", "echo \"user is $USER\"", env_quotes, expected_cmds_tc26, 1 },
        { "TC27: Single Quoted Arg with Var", "echo \'user is $USER\'", env_quotes, expected_cmds_tc27, 1 },
        { "TC28: Mixed Quotes and Var", "echo \"Hello \'$USER\' from $HOST\"", env_quotes, expected_cmds_tc28, 1 },
        { "TC29: Quoted Redirect Filename (Double)", "ls > \"output file.txt\"", env_empty, expected_cmds_tc29, 1 },
        { "TC30: Quoted Redirect Filename (Single)", "cat < \'input file.txt\'", env_empty, expected_cmds_tc30, 1 },
        { "TC31: Quoted Redirect Filename with Var (Double)", "ls > \"$FILE.txt\"", env_quotes, expected_cmds_tc31, 1 },
        { "TC32: Quoted Redirect Filename with Var (Single)", "ls > \'$FILE.txt\'", env_quotes, expected_cmds_tc32, 1 },
        { "TC33: Heredoc with Double Quoted Delimiter", "cat << \"EOF\"", env_empty, expected_cmds_tc33, 1 },
        { "TC34: Heredoc with Single Quoted Delimiter", "cat << \'EOF\'", env_empty, expected_cmds_tc34, 1 },
        { "TC35: Heredoc with Unquoted Delimiter (no expansion on delim)", "cat << EOF_NOEXPAND", env_empty, expected_cmds_tc35, 1 },
        { "TC36: Empty string from double quotes", "echo \"\"", env_empty, expected_cmds_tc36, 1 },
        { "TC37: Empty string from single quotes", "echo \'\'", env_empty, expected_cmds_tc37, 1 },
        { "TC38: Command with empty string arg", "ls \"\" -l", env_empty, expected_cmds_tc38, 1 },
        { "TC40: Heredoc with unquoted non-existent var as delim", "cat << UNKNOWN_VAR", env_quotes, expected_cmds_tc40, 1 },
        // $? expansion tests
        { "TC41: Expand $?", "echo $?", env_empty, expected_cmds_tc41, 1 },
        { "TC42: Expand $? with other var", "echo $? $USER", env_quotes, expected_cmds_tc42, 1 },
        { "TC43: Expand $? in double quotes", "echo \"$? \"", env_empty, expected_cmds_tc43, 1 },
        { "TC44: Expand $? in single quotes", "echo \'$? \'", env_empty, expected_cmds_tc44, 1 },
        // Additional variable expansion tests
        { "TC45: $HOME concatenated with text", "echo \"$HOME\"hey", env1, expected_cmds_tc45, 1 },
        { "TC46: $HOME with space after", "echo \"$HOME\" hey", env1, expected_cmds_tc46, 1 },
        { "TC47: $HOME concatenated with $HOME", "echo \"$HOME\"$HOME", env1, expected_cmds_tc47, 1 },
        { "TC48: $USER with space before $HOME", "echo \"$USER\" $HOME", env1, expected_cmds_tc48, 1 },
        { "TC49: $HOME with single quoted $HOME", "echo \"$HOME\"'$HOME'", env1, expected_cmds_tc49, 1 }
    };

    int num_tests = sizeof(tests) / sizeof(TestCase);
    int passed_count = 0;

    for (int i = 0; i < num_tests; i++) {
        printf("Running %s: Input=\"%s\"\n", tests[i].test_name, tests[i].input_str);

        t_token *tokens = parse_input_to_tokens(tests[i].input_str);
        t_token *original_tokens_for_freeing = tokens; // Keep original head for freeing

        // Check for empty string or string with only three spaces
        bool is_empty_or_three_spaces = (tests[i].input_str[0] == '\0') || 
                                        (tests[i].input_str[0] == ' ' && 
                                         tests[i].input_str[1] == ' ' && 
                                         tests[i].input_str[2] == ' ' && 
                                         tests[i].input_str[3] == '\0');

        if (!tokens && !is_empty_or_three_spaces) { 
            // For TC7 (empty) and TC8 (spaces), tokens might be NULL and that's okay.
            if (tests[i].num_expected_cmds > 0) { // If we expected commands but got NULL tokens
                printf("  PARSER: parse_input_to_tokens returned NULL unexpectedly.\n");
            }
        }
        
        // It's possible for valid empty input to result in NULL tokens.
        // Only proceed if tokens exist or if we expect 0 commands anyway.
        if (tokens && !validate_syntax(&tokens)) { // validate_syntax takes t_token**
            printf("  SYNTAX: Invalid syntax detected.\n");
            if (tests[i].num_expected_cmds == 0) { // If we expected 0 commands due to syntax error
                 printf("    PASS (Expected no commands due to syntax error)\n");
                 passed_count++;
            } else {
                printf("    FAIL (Syntax error, but commands were expected or behavior undefined)\n");
            }
            if (original_tokens_for_freeing) free_token_list(&original_tokens_for_freeing);
            // No commands to free as create_commandlst wouldn't be called or would fail.
            printf("------------------------------------\n");
            continue;
        }
        
        // Note: validate_syntax might advance `tokens` if it were to correct/modify the list.
        // The provided snippet doesn't show it modifying `*tokens`.
        // `create_commandlst` definitely advances the `tokens` pointer it receives.
        // So we pass the address of the current `tokens` pointer.
        t_command *commands = NULL;
        if (tokens || tests[i].num_expected_cmds == 0) { // Only try to create commands if tokens exist or if we expect 0 commands (e.g. empty input)
             commands = create_commandlst(&tokens); // `tokens` pointer is advanced here
        }


        if (!commands && tests[i].num_expected_cmds > 0) {
            printf("  PARSER: create_commandlst returned NULL unexpectedly.\n");
            // This can happen for valid syntax but e.g. memory error, or if tokenizer returned NULL and it was passed.
        }
        
        if (commands) { // Only expand if commands were successfully parsed
            expander_loop(commands, tests[i].env);
        }

        printf("  Actual Output (after expansion):\n");
        t_command *current_cmd_debug = commands;
        int cmd_idx_debug = 0;
        if (!current_cmd_debug && tests[i].num_expected_cmds == 0) {
             printf("    (No commands - as expected for this test case)\n");
        } else if (!current_cmd_debug) {
             printf("    (No commands - unexpectedly)\n");
        }
        while(current_cmd_debug) {
            print_command_details(current_cmd_debug, cmd_idx_debug++);
            current_cmd_debug = current_cmd_debug->next;
        }


        if (compare_results(commands, &tests[i])) {
            printf("    PASS\n");
            passed_count++;
        } else {
            printf("    FAIL\n");
        }

        if (original_tokens_for_freeing) {
            free_token_list(&original_tokens_for_freeing);
        }
        if (commands) {
            free_command_list_test(commands);
        }
        printf("------------------------------------\n");
    }

    printf("\nTests Summary: %d / %d passed.\n", passed_count, num_tests);

    return (passed_count == num_tests) ? 0 : 1;
}

// Make sure to link with:
// - tokenizer.c, validate_syntax_token.c, command_parser.c, expansion.c
// - All their dependencies (libft, other utils)
// - Functions like free_token_list, is_dollar, remove_quotes etc.
// - Actual definitions for t_command, t_redir, and t_token_type enum.
