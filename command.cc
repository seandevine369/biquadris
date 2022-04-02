#include <string>
#include <vector>

#include "command.h"


Command::Command(int multiplier, std::string command, std::vector<std::string> args) :
	multiplier{multiplier}, command{command}, args{args} {}

int Command::getMultiplier() {
	return multiplier;
}

std::string Command::getCommand() {
	return command;
}

std::vector<std::string> Command::getArgs() {
	return args;
}