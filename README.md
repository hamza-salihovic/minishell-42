*This project has been created as part of the 42 curriculum by hasaliho and vpoka.*

# minishell

A small Unix shell written in **C**, modelled on Bash. It reads a line, splits it into tokens, expands variables, sets up pipes and redirections, and runs the commands in child processes.

## Features

- **Prompt and history** with GNU Readline
- **Running programs** by absolute path, relative path, or lookup in `PATH`
- **Pipes** between any number of commands: `ls / | grep etc | wc -l`
- **Redirections:** `<`, `>`, `>>`, and heredocs with `<<`
- **Quotes:** single quotes keep text literal, double quotes still expand variables
- **Variables:** `$NAME` and the last exit status `$?`, with word splitting on unquoted values
- **Signals:** `Ctrl+C` gives a new prompt, `Ctrl+D` exits, `Ctrl+\` is ignored at the prompt
- **Exit codes** like Bash, for example `127` for a command that isn't found

### Built-in commands

| Command | Notes |
| --- | --- |
| `echo` | with `-n` |
| `cd` | relative and absolute paths, updates `PWD` and `OLDPWD` |
| `pwd` | |
| `export` | without arguments it lists the variables sorted |
| `unset` | |
| `env` | |
| `exit` | with an optional exit code |

`&&`, `||`, `;` and wildcards are not supported, because the mandatory part of the project doesn't include them.

## Build and run

You need a C compiler, `make`, and the Readline headers.

```bash
sudo apt install build-essential libreadline-dev   # Debian / Ubuntu

git clone https://github.com/hamza-salihovic/minishell-42.git
cd minishell-42
make
./minishell
```

| Rule | Effect |
| --- | --- |
| `make` | Build `minishell` |
| `make test` | Build it and run it under Valgrind, hiding Readline's own leaks |
| `make clean` | Remove the object files |
| `make fclean` | `clean`, and remove the binary |
| `make re` | Rebuild from scratch |

### Example

```text
minishell> export NAME=world
minishell> echo "hello $NAME" | tr a-z A-Z
HELLO WORLD
minishell> cat << EOF > note.txt
here-document> saved by $NAME
here-document> EOF
minishell> cat < note.txt
saved by world
minishell> nosuchcommand
nosuchcommand: command not found
minishell> echo $?
127
```

## How it works

1. **Tokenize** (`src/parsing/`): the input line becomes a list of words and operators. Unclosed quotes and misplaced operators are reported as syntax errors.
2. **Parse** (`src/parsing/`): the tokens become a linked list of commands, each with its arguments and redirections.
3. **Expand** (`src/expansion/`): variables are replaced, unquoted results are split into words, and quotes are removed.
4. **Execute** (`src/execution/`): heredocs are read first, then the pipes are created and each command runs in its own process. A single built-in runs in the shell itself, so that `cd` and `export` keep their effect.

```text
includes/          headers
libft/             our own C standard library helpers, including ft_printf
src/
  main.c           prompt loop
  parsing/         tokenizer, syntax check, command list
  expansion/       variables, word splitting, quotes
  execution/       pipes, redirections, PATH lookup, heredocs
  built-ins/       cd, echo, env, exit, export, pwd, unset
  utils/           signals, environment, memory tracking, exit status
minishell.supp     Valgrind suppressions for Readline
```

## Authors

Built by a team of two at 42 Vienna:

- **hasaliho** (Hamza Salihovic): mainly parsing, variable expansion and word splitting
- **vpoka**: mainly command execution, pipes, heredocs and the built-in commands

For this public version, commit messages were rewritten for clarity and private email addresses were removed. Authors and dates are unchanged.
