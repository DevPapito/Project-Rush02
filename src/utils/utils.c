#include "rush02.h"

size_t	ft_strlen(const char *s)
{
	size_t	i;

	if (!s)
		return (0);
	i = 0;
	while (s[i])
		i++;
	return (i);
}

int	ft_strcmp(const char *a, const char *b)
{
	size_t	i;

	if (!a || !b)
		return (a != b);
	i = 0;
	while (a[i] && b[i] && a[i] == b[i])
		i++;
	return ((unsigned char)a[i] - (unsigned char)b[i]);
}

void	*ft_memcpy(void *dst, const void *src, size_t n)
{
	unsigned char		*d;
	const unsigned char	*s;
	size_t				i;

	if (!dst || !src)
		return (dst);
	d = (unsigned char *)dst;
	s = (const unsigned char *)src;
	i = 0;
	while (i < n)
	{
		d[i] = s[i];
		i++;
	}
	return (dst);
}

void	*ft_memset(void *dst, int c, size_t n)
{
	unsigned char	*d;
	size_t			i;

	if (!dst)
		return (dst);
	d = (unsigned char *)dst;
	i = 0;
	while (i < n)
	{
		d[i] = (unsigned char)c;
		i++;
	}
	return (dst);
}

char	*ft_strdup(const char *s)
{
	char	*out;
	size_t	len;

	if (!s)
		return (NULL);
	len = ft_strlen(s);
	out = malloc(len + 1);
	if (!out)
		return (NULL);
	ft_memcpy(out, s, len + 1);
	return (out);
}

char	*ft_strndup(const char *s, size_t n)
{
	char	*out;
	size_t	i;

	if (!s)
		return (NULL);
	out = malloc(n + 1);
	if (!out)
		return (NULL);
	i = 0;
	while (i < n && s[i])
	{
		out[i] = s[i];
		i++;
	}
	out[i] = '\0';
	return (out);
}

int	ft_isdigit(int c)
{
	return (c >= '0' && c <= '9');
}

int	ft_isblank(int c)
{
	return (c == ' ' || c == '\t' || c == '\r');
}

size_t	ft_utoa(unsigned int n, char *buf)
{
	char	tmp[10];
	size_t	len;
	size_t	i;

	if (n == 0)
	{
		buf[0] = '0';
		buf[1] = '\0';
		return (1);
	}
	len = 0;
	while (n > 0)
	{
		tmp[len++] = (char)('0' + n % 10);
		n /= 10;
	}
	i = 0;
	while (i < len)
	{
		buf[i] = tmp[len - 1 - i];
		i++;
	}
	buf[len] = '\0';
	return (len);
}

int	ft_putstr_fd(const char *s, int fd)
{
	size_t	len;
	size_t	off;
	ssize_t	ret;

	if (!s)
		return (1);
	len = ft_strlen(s);
	off = 0;
	while (off < len)
	{
		ret = write(fd, s + off, len - off);
		if (ret <= 0)
			return (0);
		off += (size_t)ret;
	}
	return (1);
}
