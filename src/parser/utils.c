#include "rush02.h"

int	is_digit(char c)
{
	return (c >= '0' && c <= '9');
}

int	is_lower(char c)
{
	return (c >= 'A' && c <= 'Z');
}

int ft_strlen(char *s)
{
	int i = 0;

	while (s[i])
		i++;
	return (i);
}

char	*trim(char *s)
{
	char	*start;
	char	*end;

	if (!s)
		return (NULL);
	start = s;
	while (*start == SPACE)
		start++;
	end = start;
	while (*end)
		end++;
	while (end > start && *(end - 1) == SPACE)
		end--;
	*end = '\0';
	return (start);
}

void	ft_putstr(char *s)
{
	while(*s)
		write(1, s++, 1);
}

int	is_valid_dicionary_file(char *ref)
{
	char	*ext;
	int		i;
	int		j;

	if (!ref)
		return (0);
	ext = ".dict";
	i = ft_strlen(ref) - 1;
	j = ft_strlen(ext) - 1;
	while (j >= 0 && i >= 0 && ref[i] == ext[j])
	{
		i--;
		j--;
	}
	return (j < 0);
}
