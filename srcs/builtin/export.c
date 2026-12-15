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
	{
		return (0);
	}
	i++;
	while(assign[i])
	{
		if (assign[i] == '=')
			break ;
		if (assign[i] != '_' && !ft_isalnum(assign[i]))
		{
			printf("\nerror\n\n");
			return (0);
		}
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

int	export_set(t_shell *sh, t_cmd *cmd)
{
	t_word *args;

	args = cmd->words->next;
	while (args)
	{
		if (is_valid_identifier(args->text) == 0)
		{
			put_error("export", args->text, "not a valid identifier");
			args = args->next;
			continue ;
		}
		if(ft_set_env(sh, args->text))
			return (1);
		args = args->next;
	}
	return (1);
}

//export_set(sh, arg, n)
//  Store the key/value pair parsed from arg in the environment.

//export_list(sh)
  //List entries when called with no arguments.
void	print_export_entry(t_env_entry *entry)
{
	if (!entry || !entry->key)
		return ;
	printf("declare -x %s", entry->key);
	if (entry->val)
		printf("=\"%s\"", entry->val);
	printf("\n");
}

int	export_list(t_shell *sh)
{
	t_env_entry *head;

	head = sh->env->head;
	while (head)
	{
		print_export_entry(head);
		head = head->next;
	}
	return (0);
}

int builtin_export(t_shell *sh, t_cmd *cmd)
{
	if (cmd->words->next == NULL)
		return export_list(sh);
	return export_set(sh, cmd);
}
//builtin_export(sh, argv)
  //Validate identifiers, then store pairs. No options.
//bash: export: `5': not a valid identifier