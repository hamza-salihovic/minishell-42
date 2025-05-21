/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expansion.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hasaliho                                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/07 10:57:25 by vpoka             #+#    #+#             */
/*   Updated: 2025/05/21 13:36:22 by hasaliho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

/* int	expand(int newest_exit, t_command *commands)
{
	
} */

// Simple local implementation of env_var_pos for testing purposes
// Returns the index of the environment variable with the given name, or -1 if not found
static int tmp_env_var_pos(const char *name, const char **env)
{
    int i = 0;
    size_t len;

    if (!name || !env)
        return (-1);
    len = ft_strlen(name);
    while (env[i])
    {
        // Compare up to '='
        if (ft_strncmp(env[i], name, len) == 0 && env[i][len] == '=')
            return i;
        i++;
    }
    return (-1);
}

int change_command_str(t_command *command, char **str)
{
	int i;

	i = 0;
	if(!command)
	{
		return (EXIT_FAILURE);
	}
	while (command->args[i])
	{
		free(command->args[i]);
		i++;
	}
	free(command->args);
	command->args = str;
	return (EXIT_SUCCESS);
}
/* int *change_redirect_str(t_redir *redir)
{
    return (EXIT_SUCCESS);
} */

// Returns 1 if a '$' is found outside single quotes, 0 otherwise.
// Consider returning bool if stdbool.h is used project-wide.
int is_dollar(char *str)
{
    bool is_single_quoted;

    if (!str)
        return (0); // Or handle error as appropriate
    is_single_quoted = false;
    while (*str)
    {
        if (*str == '\'')
        {
            is_single_quoted = !is_single_quoted; // Toggle state
        }
        else if (*str == '$' && !is_single_quoted)
        {
            return (1); // Found '$' outside single quotes
        }
        str++;
    }
    return (0); // No '$' found outside single quotes, or string ended
}

char    *parse_var_name(char *input)
{
    int     length;
    char    *var_name;

    if (!input || (!ft_isalpha(*input) && *input != '_'))
        return (NULL); // Invalid start character

    length = 1;
    // Check remaining characters with your helper function
    while (is_valid_variable_char(input[length]))
        length++;

    var_name = ft_substr(input, 0, length);
    return (var_name);
}

char *trimm_expanded_str(const char *str) //good one
{
	char *pos_of_equal;

	if (!str)  // Check if the input string is NULL
		return (NULL);
	pos_of_equal = ft_strchr(str, '=');
	if(!pos_of_equal)
	{
		return (ft_strdup(""));
	}
	return (ft_strdup(pos_of_equal + 1));
}

char *fusion_str(char *src, char *placeholder, char *value)
{
	char	*begin;
	char	*fusion;
	char	*fusion_begin;
	size_t	size_malloc;

	if (!src)
		return (NULL);
    if (!value || src[0] == '\0')
		return (ft_strdup(""));
    if (!placeholder || placeholder[0] == '\0')
		return (ft_strdup(src));
	if (ft_strncmp(src, placeholder, ft_strlen(src)) == 0 && ft_strlen(placeholder) <= ft_strlen(src))
		return (ft_strdup(value));
	begin = ft_strnstr(src, placeholder, ft_strlen(src));
	if (!begin)
		return (ft_strdup(src));
	size_malloc = ((ft_strlen(src)) - (ft_strlen(placeholder)) + (ft_strlen(value)));
    fusion = w_malloc(size_malloc + 1);
	fusion_begin = fusion;
	while(src && *src)
	{
		if(src < begin && *src == '$')
			src++;
		if(src == begin)
		{
			src += ft_strlen(placeholder);
			if(*value)
				ft_memcpy(fusion, value, ft_strlen(value));
			fusion += ft_strlen(value);
		}
		*fusion++ = *src++;
	}
	*fusion = '\0';
	return (fusion_begin);
}

char *update_expanded_str(char *str, char *placeholder, const char **env)
{
	int index_env;
	char *expanded_str;
	char *fusion;
	
	index_env = tmp_env_var_pos(placeholder, env);
	//env[index_env] = USER=hamza
	expanded_str = trimm_expanded_str(env[index_env]);
	//need to trimm DONE!
	fusion = fusion_str(str, placeholder, expanded_str);
	if(str)
		free(str);
	if(placeholder)
		free(placeholder);
	return (fusion);
}

void expand(char *str, const char **env)
{
	char *new_value;
	int i;
	int j;

	i = 0;
	j = 0;

	if(!is_dollar(str))
		return;
	
	while(str[i] && str[i] != '$')
	{
		i++;
	}
	if(str[i] == '\0')
		return;
	j = i;
	i++;
	new_value = parse_var_name(str + i);
	if(!new_value)
		return;
	//here a function that updates str with the new value and frees stuff
	str = update_expanded_str(str, new_value, env);
	// we call it again until no dollar sign left
	expand(str, env);
}

void expander_loop(t_command *commands, const char **env)
{
	t_redir		*curr_re;
	t_command	*curr;
	int			i;

	i = 0;
	curr = commands;
	
	while(curr)
	{
		curr_re = curr->redirects;
		while (curr->args[i])
		{
			if(is_dollar(curr->args[i]))
			{
				expand(curr->args[i], env);
			}
			i++;
		}
		while (curr_re)
		{
			if(curr_re->type != TOKEN_REDIR_HEREDOC && is_dollar(curr->redirects->filename))
					expand(curr->redirects->filename, env);
			curr_re = curr_re->next;
		}
		
		curr = curr->next;
	}


}
