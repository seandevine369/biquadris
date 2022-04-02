#include <string>
#include <vector>
#include <iostream>
#include <memory>

#include "board.h"
#include "observer.h"
#include "textDisplay.h"
#include "subject.h"
#include "cell.h"
#include "block.h"
#include "iBlock.h"
#include "errors.h"

#include "command.h"
#include "commandDB.h"

using namespace std;

bool executeCommand(std::string cmd, std::shared_ptr<Board> currPlayer) {
	if (cmd == "left") {
		currPlayer->left();
	} else if (cmd == "right") {
		currPlayer->right();
	} else if (cmd == "down") {
		currPlayer->down();
	} else if (cmd == "clockwise") {
		//clockwise();
	} else if (cmd == "counterclockwise") {
		//counterclockwise();
	} else if (cmd == "drop") {
		currPlayer->drop();
		
		return true;
	} else if (cmd == "levelup") {
		//levelup();
	} else if (cmd == "leveldown") {
		//leveldown();
	} else if (cmd == "norandom") {
		//norandom
	} else if (cmd == "random") {
		//random
	} else if (cmd == "sequence") {
		//sequence
	} else if (cmd == "restart") {
		//restart
	} else if (cmd == "I") {
		//I
	} else if (cmd == "J") {
		//J
	} else if (cmd == "L") {
		//L
	} else if (cmd == "O") {
		//O
	} else if (cmd == "S") {
		//S
	} else if (cmd == "Z") {
		//Z
	} else if (cmd == "T") {
		//T
	} else throw InvalidCommand();

	return false;
}

int main() {
	std::shared_ptr<Board> player1 = make_shared<Board>(11, 18, 1, 3);
	std::shared_ptr<Board> player2 = make_shared<Board>(11, 18, 1, 3);
	player1->init(player2);
	player2->init(player1);

	TextDisplay td = TextDisplay(player1, player2, 6, 38);

	player1->attach(&td);
	player2->attach(&td);

	player1->notifyObservers();

	CommandDB cmdDB = CommandDB();

	int highScore = 0;
	std::shared_ptr<Board> currPlayer = player1;
	std::shared_ptr<Board> nextPlayer = player2;

	string strCommand = "";
	bool switchPlayers = false;
	while (getline(cin, strCommand)) {
		try {
			Command cmd = cmdDB.getCommand(strCommand);
			if (cmd.getCommand() == "restart" || cmd.getCommand() == "norandom" || cmd.getCommand() == "random") {
				executeCommand(cmd.getCommand(), currPlayer);
			} else {
				for (int i = 0; i < cmd.getMultiplier(); ++i) {
					switchPlayers = executeCommand(cmd.getCommand(), currPlayer);
				}
			}
			currPlayer->notifyObservers();
	
			if (switchPlayers) {
				swap(currPlayer, nextPlayer);
			}
		} catch (InvalidCommand) {}
	}
}
