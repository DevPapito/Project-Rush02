#include "rush02.h"

static int	is_valid_number(const char *s)
{
	size_t	i;

	if (!s || !s[0])
		return (0);
	i = 0;
	while (s[i])
	{
		if (!ft_isdigit((unsigned char)s[i]))
			return (0);
		i++;
	}
	return (1);
}

static int	has_dict_extension(const char *path)
{
	size_t	len;

	if (!path)
		return (0);
	len = ft_strlen(path);
	if (len <= 5)
		return (0);
	return (ft_strcmp(path + len - 5, ".dict") == 0);
}

int	parse_args(int argc, char **argv, t_args *args)
{
	if (!args)
		return (0);
	if (argc == 2)
	{
		args->number = argv[1];
		args->dict_path = "numbers.dict";
	}
	else if (argc == 3)
	{
		args->dict_path = argv[1];
		args->number = argv[2];
	}
	else
		return (0);
	if (!is_valid_number(args->number))
		return (0);
	if (argc == 3 && !has_dict_extension(args->dict_path))
		return (0);
	return (1);
}
