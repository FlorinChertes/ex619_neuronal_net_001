
#include <test_ranges.h>

#include <iostream>
#include <string>


int main ([[maybe_unused]] int argc, [[maybe_unused]] char *argv[])
{
	std::cout << "test start main 01" << std::endl;

	test_ranges_026();
	test_ranges_027();
	test_ranges_028();
	test_ranges_028_1();
	test_ranges_028_2();

	std::cout << "test end main 01" << std::endl;
	
	return 0;
}
