#include <stdlib.h>
#include <stdio.h>

int main(void)
{
	char **str;

	str = malloc((10 * sizeof(char *)) + 1);
	printf("size: %lu\n", sizeof(str));
}