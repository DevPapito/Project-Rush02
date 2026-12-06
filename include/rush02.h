#ifndef RUSH02_H
# define RUSH02_H
# define SPACE ' '

# include <stdlib.h>
# include <unistd.h>
# include <fcntl.h>

int	is_digit(char c);
int	is_lower(char c);
int ft_strlen(char *s);
int	validate_positive_number(char *s);
int validate_open_dicionary(char *ref);
int is_valid_dicionary_file(char *ref);
char *trim(char *s);
void	ft_putstr(char *s);

#endif
