/* ------------------------------------------------------------------ */
/* export — add or list entries                                       */
/* ------------------------------------------------------------------ */

#include "libft.h"
#include "builtin.h"
#include "env.h"
#include "errors.h"


int	is_valid_identifier(const char *assign)
{
	int	i;

	if (!assign || !assign[0])
		return (0);
	i = 0;
	if (assign[i] != '_' && !ft_isalpha(assign[i]))
		return (0);
	i++;
	while(assign[i])
	{
		if (assign[i] == '=')
			break ;
		if (assign[i] != '_' && !ft_isalnum(assign[i]))
			return (0);
		i++;
	}
	return (1);
}

size_t	ft_strcspn(const char *str, char c)
{
	size_t	i;

	i = 0;
	while (str[i] && str[i] != c)
		i++;
	return (i);
}

int	export_set(t_shell *sh, char **argv)
{
	int	i;
	int ret;

	i = 1;
	ret = 0;
	while (argv[i])
	{
		if (is_valid_identifier(argv[i]) == 0)
		{
			ft_putstr_fd("minishell: export: `", STDERR_FILENO);
			ft_putstr_fd(argv[i],STDERR_FILENO);
			ft_putendl_fd("': not a valid identifier", STDERR_FILENO);
			//shell_error("export", argv[i], "not a valid identifier");
			ret = 1;
			i++;
			continue ;
		}
		if(ft_set_env(sh,argv[i]) != 0)
			return (1);
		i++;
	}
	return (ret);
}

//export_set(sh, arg, n)
//  Store the key/value pair parsed from arg in the environment.

//export_list(sh)
  //List entries when called with no arguments.
void	print_export_entry(t_env_entry *entry)
{
	if (!entry || !entry->key)
		return ;
	ft_putstr_fd("declare -x ", STDOUT_FILENO);
	ft_putstr_fd(entry->key, STDOUT_FILENO);
	if (entry->val)
	{
		ft_putchar_fd('=',STDOUT_FILENO);
		ft_putstr_fd(entry->val, STDOUT_FILENO);
	}
	ft_putchar_fd('\n', STDOUT_FILENO);
}

int	export_list(t_shell *sh)
{
	t_env_entry	*head;

	head = sh->env->head;
	while (head)
	{
		print_export_entry(head);
		head = head->next;
	}
	return (0);
}

int builtin_export(t_shell *sh, char **argv)
{
	if (argv[1] == NULL)
		return export_list(sh);
	return export_set(sh, argv);
}
//builtin_export(sh, argv)
  //Validate identifiers, then store pairs. No options.
//bash: export: `5': not a valid identifier