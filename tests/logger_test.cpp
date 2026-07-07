#include <Logger.hpp>

#include <iostream>

/*
TODO:
I have to go into the log file eventually, and check 
that it is correct, might  be difficult since there 
is the time to check too. 
*/

int main() {
	std::cout << "Logger test\n";

	LogManager::initialize("logs/");

	auto logger = LogManager::audit();
	logger.info("This is a test log");
	logger.info("This is some test arguments: {}, {}, {}, {}", 55, 13.04,
		"there is this really hot, and beautiful, and pretty, and amazing girl IK", 'a');

	std::cout << "Logger test success\n";

	return 0;
}