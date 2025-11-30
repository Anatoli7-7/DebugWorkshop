#include <iostream>

struct Password
{
	char value[16];
	bool incorrect;
	Password() : value(""), incorrect(true)
	{
	}
};

int main()
{
	std::cout << "Enter your password to continue:" << std::endl; //if you enter ******** you win 
	Password pwd;  											     //or 
	std::cin >> pwd.value;										//some string with 16 chars the incorrect flag will not be changed
															   //to fix check if the length of the string is 16 and set incorrect to false
	if (!strcmp(pwd.value, "********"))
		pwd.incorrect = false;

	if(!pwd.incorrect)
		std::cout << "Congratulations\n";

	return 0;
}
