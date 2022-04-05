#include <map>
#include <string>
#include <sstream>

#include "commandDB.h"
#include "command.h"
#include "errors.h"

CommandDB::CommandDB() {
	commands["left"] = "left";
	commands["right"] = "right";
	commands["down"] = "down";
	commands["clockwise"] = "clockwise";
	commands["counterclockwise"] = "counterclockwise";
	commands["drop"] = "drop";
	commands["levelup"] = "levelup";
	commands["leveldown"] = "leveldown";
	commands["norandom"] = "norandom";
	commands["random"] = "random";
	commands["sequence"] = "sequence";
	commands["restart"] = "restart";
	commands["I"] = "I";
	commands["J"] = "J";
	commands["L"] = "L";
	commands["O"] = "O";
	commands["S"] = "S";
	commands["Z"] = "Z";
	commands["T"] = "T";
	commands["macro"] = "macro";
	commands["rename"] = "rename";
}

std::string CommandDB::findValue(std::string key) {
	int matches = 0;
	std::string newestMatch = "";
	for (auto curr = commands.begin(); curr != commands.end(); ++curr) {
		std::string currKey = curr->first;
		if (currKey.size() >= key.size() && newestMatch != key && currKey.substr(0, key.size()) == key) {
			newestMatch = currKey;
			++matches;
		}
	}
	if (matches == 1) {
		return commands[newestMatch];
	} else throw InvalidCommand();
}

int CommandDB::getPrefixAndUpdate(std::string &s) {
	if (s.size() == 0) throw InvalidCommand();
	std::string prefix = "";
	while (s[0] >= '0' && s[0] <= '9') {
		prefix += s[0];
		if (s.size() == 1) {
			throw InvalidCommand();
		} else {
			s = s.substr(1);
		}
	}

	int multiplier = 1;
	if (prefix.size() > 0) {
		std::istringstream multiplierStream{prefix};
		multiplierStream >> multiplier;
	}
	return multiplier;
}

Command CommandDB::getCommand(std::string commandStr) {
	int multiplier = getPrefixAndUpdate(commandStr);

	std::istringstream cmdStream{commandStr};
	std::string commandKey = "";
	cmdStream >> commandKey;

	std::vector<std::string> arguments;

	std::string arg = "";
	while (cmdStream >> arg) {
		arguments.push_back(arg);
	}

	std::string command = findValue(commandKey);

	return Command(multiplier, command, arguments);
}

bool CommandDB::hasKey(std::string key) {
	for (auto curr = commands.begin(); curr != commands.end(); ++curr) {
		if (curr->first == key) return true;
	}
	return false;
}

bool CommandDB::addMacro(std::string name, std::string originalKey) {
	if (name.size() == 0 || (name[0] >= '0' && name[0] <= '9') || hasKey(name)) return false;
	commands[name] = commands[originalKey];
	return true;
}

bool CommandDB::rename(std::string oldKey, std::string newKey) {
	bool success = addMacro(newKey, oldKey);
	if (success) {
		commands.erase(oldKey);
	}
	return success;
}