#ifndef _COMMAND_DB_H_
#define _COMMAND_DB_H_

#include <map>
#include <string>

#include "command.h"

class CommandDB {
	std::map<std::string, std::string> commands;

	std::string findValue(std::string key);
	int getPrefixAndUpdate(std::string &s);
	bool hasKey(std::string key);

	public:
	CommandDB();
	Command getCommand(std::string commandStr);
	bool addMacro(std::string name, std::string originalKey);
	bool rename(std::string oldKey, std::string newKey);
};

#endif
