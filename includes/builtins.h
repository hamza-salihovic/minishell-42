/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtins.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vpoka                                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/22 18:37:39 by vpoka             #+#    #+#             */
/*   Updated: 2025/06/15 19:45:16 by vpoka            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef BUILTINS_H
# define BUILTINS_H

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

//---------------------------CD---------------------------//
//----------cd.c----------//

int		b_cd(char **args, char ***env_ptr);

//---------------------------ECHO---------------------------//
//----------echo.c----------//

int		b_echo(char **args);

//---------------------------ENV---------------------------//
//----------env.c----------//

int		b_env(char **command, char **env);

//---------------------------EXIT---------------------------//
//----------exit.c----------//

int		b_exit(int last_exit, char **args);

//---------------------------EXIT---------------------------//
//----------exit.c----------//

int		b_exit(int last_exit, char **args);

//---------------------------EXPORT---------------------------//
//----------export.c----------//

int		b_export(char **args, char ***env_ptr);

//----------export_without_args.c----------//

int		print_sorted_env_vars(const char **env);

//----------export_with_args.c----------//

int		set_env_var(char *arg, char ***env_ptr);

//---------------------------PWD---------------------------//`
//----------pwd.c----------//

int		b_pwd(void);

//---------------------------UNSET---------------------------//`
//----------unset.c----------//

int		b_unset(char **args, char ***env_ptr);

#endif
