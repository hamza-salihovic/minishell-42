#include <stdlib.h>
#include <stdio.h>

int main(void)
{
	char *str = "123456";
	char c = atoi(str);
	int i = atoi(str);
	printf("char: %i\nint: %i\n", (int)c, i);
}