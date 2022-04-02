#ifndef _COMMAND_H_
#define _COMMAND_H_

#include <string>
#include <vector>

class Command {
	int multiplier;
	std::string command;
	std::vector<std::string> args;

	public:
	Command(int, std::string, std::vector<std::string>);
	int getMultiplier();
	std::string getCommand();
	std::vector<std::string> getArgs();
};

#endif
