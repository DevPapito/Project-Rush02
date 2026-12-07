#include "rush02.h"

int	output_line(const char *text)
{
	if (!text)
		return (0);
	if (!ft_putstr_fd(text, STDOUT_FILENO))
		return (0);
	return (ft_putstr_fd("\n", STDOUT_FILENO));
}

int	error(void)
{
	ft_putstr_fd("Error\n", STDOUT_FILENO);
	return (1);
}

int	dict_error(void)
{
	ft_putstr_fd("Dict Error\n", STDOUT_FILENO);
	return (1);
}
