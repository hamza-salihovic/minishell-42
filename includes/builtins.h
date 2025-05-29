/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtins.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hasaliho                                   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/22 18:37:39 by vpoka             #+#    #+#             */
/*   Updated: 2025/05/29 11:30:42 by hasaliho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef BUILTINS_H
# define BUILTINS_H

# include "../libft/libft.h"
# include <stdio.h>

//---------------------------STRUCTS---------------------------//

typedef enum e_errors
{
	// failed memory allocation
	MEM_FAIL,
	// too many arguments
	MANY_ARGS,
	// too few arguments
	FEW_ARGS
}		t_errors;

//---------------------------UTILS---------------------------//
//----------arrays.c----------//

int		count_array_elements(const void **array);
void	free_pointer_array(void **array);
char	**deep_copy_string_array(const char **array);

//----------env.c----------//

int		env_var_pos(char *var, const char **env);
char	*get_pwd_var(char *set_var);
int		update_env_var(char *set_var, char *pwd_var, char ***env_ptr);

//----------errors.c----------//

int		std_error(char *location, int error);
int		custom_error(char *location, char *error_msg, int return_code);
int		custom_perror(char *location, char *custom_str, int return_code);

//---------------------------PWD---------------------------//`
//----------pwd.c----------//

int		b_pwd(char ***env_ptr);

//---------------------------EXIT---------------------------//
//----------exit.c----------//

int		b_exit(int last_exit, char **args);

//---------------------------ENV---------------------------//
//----------env.c----------//

int		b_env(char **env);

//---------------------------EXPORT---------------------------//
//----------export.c----------//

int		b_export(char **args, char ***env_ptr);

//----------export_without_args.c----------//

int		print_sorted_env_vars(const char **env);

//----------export_with_args.c----------//

int		set_env_var(char *arg, char ***env_ptr);

//---------------------------CD---------------------------//
//----------cd.c----------//

int		b_cd(char **args, char ***env_ptr);

//---------------------------ECHO---------------------------//
//----------echo.c----------//

int		b_echo(char **args);

#endif