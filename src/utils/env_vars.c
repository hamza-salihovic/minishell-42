/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_vars.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vpoka                                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/03 19:22:17 by vpoka             #+#    #+#             */
/*   Updated: 2025/06/23 14:27:19 by vpoka            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

/**

	* @brief Finds the position of an environment variable in the environment.
 *
 * This function searches through the environment array to locate a specific
 * environment variable by name. It performs a string comparison to match the
 * variable name followed by an equals sign, ensuring exact variable name
 * matching.
 *
 * @param var The name of the environment variable to search for. Must be a
 *            null-terminated string containing the variable name without
 *            the equals sign or value.
 * @param env A null-terminated array of environment variable strings in the
 *            format "VARIABLE=value". Each string represents one environment
 *            variable assignment.
 *
 * @return The zero-based index position of the variable in the environment
 *         array if found, or -1 if the variable is not found or if invalid
 *         parameters are provided.
 *
 * @note This function outputs an error message to stderr if called with
 *       NULL parameters.
 */
int	env_var_pos(char *var, const char **env)
{
	int	pos;
	int	var_length;

	if (!var || !env)
		return (std_error("env_vars.c/22", FEW_ARGS), -1);
	pos = 0;
	var_length = ft_strlen(var);
	while (env[pos])
	{
		if (ft_strncmp(env[pos], var, var_length) == 0
			&& env[pos][var_length] == '=')
			return (pos);
		pos++;
	}
	return (-1);
}

/**
 * @brief Retrieves the value of an environment variable by name.
 *
 * This function searches for a specific environment variable in the
 * environment array and returns a pointer to its value. The returned
 * pointer points directly to the value portion of the environment string,
 * starting after the equals sign.
 *
 * @param var The name of the environment variable whose value is to be
 *            retrieved. Must be a null-terminated string containing only
 *            the variable name without the equals sign.
 * @param env A null-terminated array of environment variable strings in the
 *            format "VARIABLE=value". Each string represents one environment
 *            variable assignment.
 *
 * @return A pointer to the value portion of the environment variable string
 *         if the variable exists and has a value, or NULL if the variable
 *         is not found, has no value, or if invalid parameters are provided.
 *
 * @note The returned pointer points to memory within the original environment
 *       array and should not be freed. This function outputs an error message
 *       to stderr if called with NULL parameters.
 *
 * @see env_var_pos()
 */
char	*get_env_var_value(char *var, const char **env)
{
	char	*var_value;
	int		var_pos;

	if (!var || !env)
		return (std_error("env_vars.c/42", FEW_ARGS), NULL);
	var_pos = env_var_pos(var, env);
	if (var_pos < 0)
		return (NULL);
	var_value = ft_strchr(env[var_pos], '=');
	if (!var_value || !(var_value + 1))
		return (NULL);
	return (var_value + 1);
}

/**
 * @brief Retrieves the current working directory path.
 *
 * This function attempts to get the current working directory by first
 * checking the PWD environment variable. If PWD is available, it creates
 * a duplicate of its value. If PWD is not set or unavailable, it falls
 * back to using the getcwd() system call to determine the current working
 * directory.
 *
 * @param env A null-terminated array of environment variable strings used
 *            to search for the PWD variable. Must contain strings in the
 *            format "VARIABLE=value".
 *
 * @return A dynamically allocated string containing the current working
 *         directory path, or NULL if the directory cannot be determined
 *         or if memory allocation fails.
 *
 * @note The returned string is dynamically allocated and must be managed
 *       by the memory tracking system. This function outputs error messages
 *       to stderr on failure.
 *
 * @warning The caller is responsible for proper memory management of the
 *          returned string through the tracking system.
 *
 * @see get_env_var_value()
 */
char	*get_cwd(const char **env)
{
	char	*cwd;

	if (!env)
		return (std_error("env_vars.c/59", FEW_ARGS), NULL);
	cwd = get_env_var_value("PWD", env);
	if (cwd)
		cwd = track(ft_strdup(cwd));
	else
		cwd = getcwd(NULL, 0);
	if (!cwd)
		return (custom_perror("env_vars.c/64", NULL), NULL);
	return (cwd);
}

/**
 * @brief Constructs an export command array for environment variable setting.
 *
 * This function creates a command array suitable for the export builtin,
 * containing the export command followed by a variable assignment in the
 * format "VARIABLE=value". The resulting array can be passed directly to
 * the export function to set an environment variable.
 *
 * @param var The name of the environment variable to be exported. Must be a
 *            valid variable name without the equals sign.
 * @param var_value The value to assign to the environment variable. Can be
 *                  any string value including empty strings.
 *
 * @return A dynamically allocated array of strings containing the export
 *         command and variable assignment, or NULL if memory allocation
 *         fails or invalid parameters are provided.
 *
 * @note All returned memory is tracked by the memory management system.
 *       The returned array follows the format: ["export", "VAR=value", NULL].
 *
 * @warning This function performs multiple memory allocations and cleanup
 *          operations. If any allocation fails, previously allocated memory
 *          is properly freed before returning NULL.
 *
 * @see update_env_var()
 */
static char	**get_export_command(char *var, char *var_value)
{
	char	**command;
	char	*tmp;

	if (!var || !var_value)
		return (std_error("env_vars.c/76", FEW_ARGS), NULL);
	command = track(ft_calloc(3, sizeof(char *)));
	if (!command)
		return (NULL);
	command[0] = track(ft_strdup("export"));
	if (!command[0])
		return (w_free(command), NULL);
	command[1] = track(ft_strjoin(var, "="));
	if (!command[1])
		return (free_pointer_array((void **)command), NULL);
	tmp = command[1];
	command[1] = track(ft_strjoin(tmp, var_value));
	w_free(tmp);
	if (!command[1])
		return (free_pointer_array((void **)command), NULL);
	return (command);
}

/**
 * @brief Updates an environment variable with a new value.
 *
 * This function modifies or creates an environment variable by constructing
 * an export command and executing it through the builtin export function.
 * It handles the complete process of updating the environment including
 * proper memory management and error handling.
 *
 * @param var The name of the environment variable to update or create. Must
 *            be a valid variable name following shell naming conventions.
 * @param var_value The new value to assign to the environment variable. Can
 *                  be any string value including empty strings.
 * @param env_ptr A pointer to the environment array pointer, allowing the
 *                function to modify the environment array if necessary.
 *
 * @return Returns 0 on success, or ERROR on failure including invalid
 *         parameters, memory allocation failures, or export command errors.
 *
 * @note This function internally uses the export builtin to ensure proper
 *       environment variable handling and validation. All temporary memory
 *       is properly cleaned up regardless of success or failure.
 *
 * @warning The env_ptr parameter must point to a valid environment array
 *          pointer that can be modified by the export operation.
 *
 * @see get_export_command()
 * @see b_export()
 */
int	update_env_var(char *var, char *var_value, char ***env_ptr)
{
	char	**pwd;
	int		export_res;

	if (!var || !var_value || !env_ptr)
		return (std_error("env_vars.c/59", FEW_ARGS), ERROR);
	pwd = get_export_command(var, var_value);
	if (!pwd)
		return (ERROR);
	export_res = b_export(pwd, env_ptr);
	free_pointer_array((void **)pwd);
	return (export_res);
}
