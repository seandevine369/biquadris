#include <string>
#include <cstring>
#include <vector>
#include <iostream>
#include <fstream>
#include <sstream>
#include <memory>

#include "board.h"
#include "observer.h"
#include "textDisplay.h"
#include "graphicDisplay.h"
#include "subject.h"
#include "cell.h"
#include "block.h"
#include "iBlock.h"
#include "jBlock.h"
#include "lBlock.h"
#include "tBlock.h"
#include "oBlock.h"
#include "sBlock.h"
#include "zBlock.h"
#include "starBlock.h"
#include "errors.h"

#include "command.h"
#include "commandDB.h"

using namespace std;

bool executeCommand(std::string cmd, vector<string> args, std::shared_ptr<Board> currPlayer, CommandDB &cmdDB) {
	if (cmd == "left") {
		currPlayer->left();
	} else if (cmd == "right") {
		currPlayer->right();
	} else if (cmd == "down") {
		currPlayer->down();
	} else if (cmd == "clockwise") {
		currPlayer->clockwise();
	} else if (cmd == "counterclockwise") {
		currPlayer->counterclockwise();
	} else if (cmd == "drop") {
		currPlayer->drop();
		return true;
	} else if (cmd == "levelup") {
		currPlayer->levelup();
	} else if (cmd == "leveldown") {
		currPlayer->leveldown();
	} else if (cmd == "norandom") {
		if (args.size() == 0) throw InvalidCommand();
		currPlayer->norandom(args[0]);
	} else if (cmd == "random") {
		currPlayer->random();
	} else if (cmd == "sequence") {
		if (args.size() == 0) throw InvalidCommand();

		ifstream cmdStream(args[0]);
		string curr = "";

		while (cmdStream >> curr) {
			Command newCmd = cmdDB.getCommand(curr);
			for (int i = 0; i < newCmd.getMultiplier(); ++i) {
					executeCommand(newCmd.getCommand(), newCmd.getArgs(), currPlayer, cmdDB);
			}
		}
	} else if (cmd == "I") {
		currPlayer->changeFalling('I');
	} else if (cmd == "J") {
		currPlayer->changeFalling('J');
	} else if (cmd == "L") {
		currPlayer->changeFalling('L');
	} else if (cmd == "O") {
		currPlayer->changeFalling('O');
	} else if (cmd == "S") {
		currPlayer->changeFalling('S');
	} else if (cmd == "Z") {
		currPlayer->changeFalling('Z');
	} else if (cmd == "T") {
		currPlayer->changeFalling('T');
	} else throw InvalidCommand();

	return false;
}

int main(int argc, char *argv[]) {
	bool noGraphic = false;
	bool isSeed = false;
	int seed = 0;
	int level = 0;
	string script1 = "biquadris_sequence1.txt";
	string script2 = "biquadris_sequence2.txt";
	for (int i = 1; i < argc; ++i) {
		if (strcmp(argv[i], "-text") == 0) {
			noGraphic = true;
		} else if (strcmp(argv[i], "-seed") == 0) {
			isSeed = true;
			istringstream parseStream{argv[i + 1]};
			parseStream >> seed;
			++i;
		} else if (strcmp(argv[i], "-scriptfile1") == 0) {
			script1 = argv[i + 1];
			++i;
		} else if (strcmp(argv[i], "-scriptfile2") == 0) {
			script2 = argv[i + 1];
			++i;
		} else if (strcmp(argv[i], "-startlevel") == 0) {
			istringstream parseStream{argv[i + 1]};
			parseStream >> level;
			++i;
		}
	}
	std::shared_ptr<Board> player1 = make_shared<Board>(11, 18, 3, level, script1);
	std::shared_ptr<Board> player2 = make_shared<Board>(11, 18, 3, level, script2);
	if (isSeed) {
		player1->setSeed(seed);
		player2->setSeed(seed);
	}
	player1->init(player2);
	player2->init(player1);

	TextDisplay td = TextDisplay(player1, player2, 6, 36);
	GraphicDisplay gd = GraphicDisplay(player1, player2);


	

	player1->attach(&td);
	player2->attach(&td);
	player1->attach(&gd);
	player2->attach(&gd);

	if (noGraphic) {
		player1->detach(&gd);
		player2->detach(&gd);
	}

	player1->notifyObservers();

	CommandDB cmdDB = CommandDB();

	std::shared_ptr<Board> currPlayer = player1;
	std::shared_ptr<Board> nextPlayer = player2;

	string strCommand = "";
	bool switchPlayers = false;
	while (getline(cin, strCommand)) {
		try {
			Command cmd = cmdDB.getCommand(strCommand);
			if (cmd.getCommand() == "macro") {
				if (cmd.getArgs().size() < 2) throw InvalidCommand();
				bool success = cmdDB.addMacro(cmd.getArgs()[0], cmd.getArgs()[1]);
				if (!success) throw InvalidCommand();
			} else if (cmd.getCommand() == "rename") {
				if (cmd.getArgs().size() < 2) throw InvalidCommand();
				bool success = cmdDB.rename(cmd.getArgs()[0], cmd.getArgs()[1]);
				if (!success) throw InvalidCommand();
			} else if (cmd.getCommand() == "restart") {
				player1->restart();
				player2->restart();
				currPlayer = player1;
				nextPlayer = player2;
			} else if (cmd.getCommand() == "norandom" || cmd.getCommand() == "random") {
				executeCommand(cmd.getCommand(), cmd.getArgs(), currPlayer, cmdDB);
			} else {
				for (int i = 0; i < cmd.getMultiplier(); ++i) {
					switchPlayers = executeCommand(cmd.getCommand(), cmd.getArgs(), currPlayer, cmdDB);
				}
			}
			currPlayer->notifyObservers();
	
			if (switchPlayers) {
				swap(currPlayer, nextPlayer);
			}
		} catch (NoAddSpace) {
			if (currPlayer == player1) {
				std::cout << "GAME OVER: PLAYER 2 WINS!!!" << endl;
			} else {
				std::cout << "GAME OVER: PLAYER 1 WINS!!!" << endl;
			}
			break;
		} catch (InvalidCommand) {
		} catch (SwitchPlayer) {
			currPlayer->notifyObservers();
			swap(currPlayer, nextPlayer);
		}
	}
}
