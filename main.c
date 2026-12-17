#include <stdio.h>
#include "ft_printf.h"

static void	check(int r1, int r2)
{
	if (r1 == r2)
		printf("   return OK  (%d)\n\n", r1);
	else
		printf("   return KO  real: %d | mine: %d\n\n", r1, r2);
}

int	main(void)
{
	int		r1;
	int		r2;
	char	*n;

	n = NULL;

	// /* ---- plain text ---- */
	// r1 = printf("real: hello\n");
	// fflush(stdout);
	// r2 = ft_printf("mine: hello\n");
	// check(r1, r2);

	// /* ---- %c and %% ---- */
	// r1 = printf("real: [%c] [%%]\n", 'A');
	// fflush(stdout);
	// r2 = ft_printf("mine: [%c] [%%]\n", 'A');
	// check(r1, r2);

	// /* ---- %s: a normal string ---- */
	// r1 = printf("real: [%s]\n", "hello");
	// fflush(stdout);
	// r2 = ft_printf("mine: [%s]\n", "hello");
	// check(r1, r2);

	// /* ---- %s: empty string ---- */
	// r1 = printf("real: [%s]\n", "");
	// fflush(stdout);
	// r2 = ft_printf("mine: [%s]\n", "");
	// check(r1, r2);

	// /* ---- %s: NULL ---- */
	// r1 = printf("real: [%s]\n", n);
	// fflush(stdout);
	// r2 = ft_printf("mine: [%s]\n", n);
	// check(r1, r2);

	// /* ---- %s: two strings ---- */
	// r1 = printf("real: %s and %s\n", "one", "two");
	// fflush(stdout);
	// r2 = ft_printf("mine: %s and %s\n", "one", "two");
	// check(r1, r2);

	// /* ---- mixed ---- */
	// r1 = printf("real: %c%s%%\n", 'A', "bc");
	// fflush(stdout);
	// r2 = ft_printf("mine: %c%s%%\n", 'A', "bc");
	// check(r1, r2);

	r1 = printf("real: %p\n", (void *)&r1);
fflush(stdout);
r2 = ft_printf("mine: %p\n", (void *)&r1);
check(r1, r2);

r1 = printf("real: %p\n", (void *)n);
fflush(stdout);
r2 = ft_printf("mine: %p\n", (void *)n);
check(r1, r2);
	return (0);
}