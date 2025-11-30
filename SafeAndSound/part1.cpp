#include "part1.h"
#include <iostream>


char* string_copy(char* dest, unsigned int destsize, char* src)
{
	if (destsize == 0) return dest;
	int n = std::strlen(src);
	int to_copy = (n < destsize - 1) ? n : destsize - 1;
	std::memcpy(dest, src, to_copy);
	dest[to_copy] = '\0';
}

void part1()
{
	char password[] = "secret";
	char dest[12];
	char src[] = "hello world!";

	string_copy(dest, 12, src);

	std::cout << src << std::endl;
	std::cout << dest << std::endl;
}
