#include <string>
#include <vector>
#include <iostream>
#include <sstream>
#include <fstream>
#include <cstdlib>

#include "board.h"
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

Board::Board(int width, int height, int overflowRows, int level, std::string scriptFile) : 
	WIDTH{width}, HEIGHT{height}, OVERFLOW_ROWS{overflowRows}, isInitialized{false}, isRandom{true}, isBlind{false},
	isHeavy{false}, level{level}, score{0}, highScore{0}, dryStreak{0}, opp{nullptr}, falling{nullptr}, next{nullptr} {
	scriptStream.open(scriptFile);

	for (int row = 0; row < height; ++row) {
		std::vector<std::shared_ptr<Cell>> currRow;
		for (int col = 0; col < width; ++col) {
			currRow.emplace_back(nullptr);
		}
		cells.push_back(currRow);
	}
}

void Board::init(std::shared_ptr<Board> b) {
	level = capLevel(level);
	opp = b;
	falling = nextBlock();
	falling->addToBoard();
	next = nextBlock();
	isInitialized = true;
}

void Board::left() {
	falling->shift('l');
	if (isHeavy) {
		if (!down() || !down()) {
			drop();
			throw SwitchPlayer();
		} 
	}
}

void Board::right() {
	falling->shift('r');
	if (isHeavy) {
		if (!down() || !down()) {
			drop();
			throw SwitchPlayer();
		}
	}
}

bool Board::down() {
	return falling->shift('d');
}

void Board::drop() {
	falling->drop();
	checkClears();
	falling = next;
	falling->addToBoard();
	next = nextBlock();
	clearEffects();
}

void Board::clockwise() {
	falling->rotate(true);
}

void Board::counterclockwise() {
	falling->rotate(false);
}

void Board::changeFalling(char type) {
	falling->removeFromBoard();
	if (type == 'I') {
		falling = std::make_shared<IBlock>(*this);
	} else if (type == 'J') {
		falling = std::make_shared<JBlock>(*this);
	} else if (type == 'L') {
		falling = std::make_shared<LBlock>(*this);
	} else if (type == 'O') {
		falling = std::make_shared<OBlock>(*this);
	} else if (type == 'S') {
		falling = std::make_shared<SBlock>(*this);
	} else if (type == 'Z') {
		falling = std::make_shared<ZBlock>(*this);
	} else if (type == 'T') {
		falling = std::make_shared<TBlock>(*this);
	} else {
		falling->addToBoard();
		throw InvalidCommand();
	}
	if (level >= 3) {
		falling->makeHeavy();
	}
	falling->addToBoard();
}

int Board::capLevel(int n) {
	if (n > 4) {
		n = 4;
	}
	if (n < 0) {
		n = 0;
	}
	return n;
}

void Board::levelup() {
	level = capLevel(level + 1);
}

void Board::leveldown() {
	level = capLevel(level - 1);
}

void Board::restart() {
	score = 0;
	dryStreak = 0;
	for (int row = 0; row < getHeight(); ++row) {
		for (int col = 0; col < getWidth(); ++col) {
			removeCellAt(col, row);
		}
	}
	falling = nextBlock();
	falling->addToBoard();
	next = nextBlock();
}

void Board::norandom(std::string fileName) {
	isRandom = false;
	noRandomStream.open(fileName);
}

void Board::random() {
	isRandom = true;
}

std::shared_ptr<Block> Board::nextBlockFromStream(std::ifstream &in) {
	std::string s;
	if (!(in >> s)) {
		in.clear();
		in.seekg(0);
		in >> s;
	}

	std::shared_ptr<Block> b = nullptr;
	if (s == "I") {
		b = std::make_shared<IBlock>(*this);
	} else if (s == "J") {
		b = std::make_shared<JBlock>(*this);
	} else if (s == "L") {
		b = std::make_shared<LBlock>(*this);
	} else if (s == "O") {
		b = std::make_shared<OBlock>(*this);
	} else if (s == "T") {
		b = std::make_shared<TBlock>(*this);
	} else if (s == "S") {
		b = std::make_shared<SBlock>(*this);
	} else if (s == "Z") {
		b = std::make_shared<ZBlock>(*this);
	} else {
		throw InvalidGeneration();
	}
	return b;
}

void Board::setSeed(int seed) {
	if (seed < 0) {
		throw NegativeSeed();
	}
	srand(seed);
}

int Board::getRandom(int start, int end) {
	if (start > end) {
		throw InvalidRange();
	}
	return rand() % (end - start + 1) + start;
}

std::shared_ptr<Block> Board::nextBlockNoRandom() {
	if (isRandom) throw InvalidCommand();
	return nextBlockFromStream(noRandomStream);
}

std::shared_ptr<Block> Board::nextBlockL0() {
	return nextBlockFromStream(scriptStream);
}

std::shared_ptr<Block> Board::nextBlockL1() {
	int randomNum = getRandom(1, 12);
	std::shared_ptr<Block> b = nullptr;
	if (randomNum == 1 || randomNum == 2) {
		b = std::make_shared<IBlock>(*this);
	} else if (randomNum == 3 || randomNum == 4) {
		b = std::make_shared<JBlock>(*this);
	} else if (randomNum == 5 || randomNum == 6) {
		b = std::make_shared<LBlock>(*this);
	} else if (randomNum == 7 || randomNum == 8) {
		b = std::make_shared<OBlock>(*this);
	} else if (randomNum == 9 || randomNum == 10) {
		b = std::make_shared<TBlock>(*this);
	} else if (randomNum == 11) {
		b = std::make_shared<SBlock>(*this);
	} else if (randomNum == 12) {
		b = std::make_shared<ZBlock>(*this);
	} else {
		throw InvalidGeneration();
	}
	return b;
}

std::shared_ptr<Block> Board::nextBlockL2() {
	int randomNum = getRandom(1, 7);
	std::shared_ptr<Block> b = nullptr;
	if (randomNum == 1) {
		b = std::make_shared<IBlock>(*this);
	} else if (randomNum == 2) {
		b = std::make_shared<JBlock>(*this);
	} else if (randomNum == 3) {
		b = std::make_shared<LBlock>(*this);
	} else if (randomNum == 4) {
		b = std::make_shared<OBlock>(*this);
	} else if (randomNum == 5) {
		b = std::make_shared<TBlock>(*this);
	} else if (randomNum == 6) {
		b = std::make_shared<SBlock>(*this);
	} else if (randomNum == 7) {
		b = std::make_shared<ZBlock>(*this);
	} else {
		throw InvalidGeneration();
	}
	return b;
}

std::shared_ptr<Block> Board::nextBlockL3() {
	std::shared_ptr<Block> b = nullptr;
	if (isRandom) {
		int randomNum = getRandom(1, 9);
		if (randomNum == 1) {
			b = std::make_shared<IBlock>(*this);
		} else if (randomNum == 2) {
			b = std::make_shared<JBlock>(*this);
		} else if (randomNum == 3) {
			b = std::make_shared<LBlock>(*this);
		} else if (randomNum == 4) {
			b = std::make_shared<OBlock>(*this);
		} else if (randomNum == 5) {
			b = std::make_shared<TBlock>(*this);
		} else if (randomNum == 6 || randomNum == 7) {
			b = std::make_shared<SBlock>(*this);
		} else if (randomNum == 8 || randomNum == 9) {
			b = std::make_shared<ZBlock>(*this);
		} else {
			throw InvalidGeneration();
		}
	} else {
		b = nextBlockNoRandom();
	}
	b->makeHeavy();
	return b;
}

std::shared_ptr<Block> Board::nextBlockL4() {
	if (dryStreak % 5 == 0) {
		std::shared_ptr<Block> b = std::make_shared<StarBlock>(*this);
		b->addToBoard();
		b->drop();
	}
	return nextBlockL3();
}

std::shared_ptr<Block> Board::nextBlock() {
	if (level == 0) {
		return nextBlockL0();
	} else if (level == 1) {
		return nextBlockL1();
	} else if (level == 2) {
		return nextBlockL2();
	} else if (level == 3) {
		return nextBlockL3();
	} else if (level == 4) {
		return nextBlockL4();
	} else {
		throw InvalidCommand();
	}
}

int Board::getWidth() {
	return WIDTH;
}

int Board::getHeight() {
	return HEIGHT;
}

int Board::getLevel() {
	return level;
}

int Board::getScore() {
	return score;
}

int Board::getHighScore() {
	return highScore;
}

std::shared_ptr<Block> Board::getNext() {
	return next;
}

int Board::getOverflowRows() {
	return OVERFLOW_ROWS;
}

bool Board::inRange(int x, int y) {
	return x >= 0 && x < getWidth() && y >= 0 && y < getHeight();
}

bool Board::isOpenCellAt(int x, int y) {
	return !cellAt(x,y) || cellAt(x,y)->isInBlock();
}

std::shared_ptr<Cell> Board::cellAt(int x, int y) {
	if (!inRange(x,y)) throw CoordinatesOutOfBounds();
	return cells[y][x];
}

void Board::setCell(int x, int y, std::shared_ptr<Cell> c) {
	if (!inRange(x,y)) throw CoordinatesOutOfBounds();
	if (cells[y][x]) throw SpotTaken();
	cells[y][x] = c;
}

void Board::replaceCell(int x, int y, std::shared_ptr<Cell> c) {
	if (!inRange(x,y)) throw CoordinatesOutOfBounds();
	cells[y][x] = c;
}

void Board::removeCellAt(int x, int y) {
	if (!inRange(x,y)) throw CoordinatesOutOfBounds();
	cells[y][x] = nullptr;
}

bool Board::inBlindRange(int x, int y) {
	const int blindEdgeLength = 2;
	return x >= blindEdgeLength && x < getWidth() - blindEdgeLength && y >= getOverflowRows() + blindEdgeLength && y < getHeight() - blindEdgeLength - 1;
}

char Board::cellAtToString(int x, int y) {
	if (!inRange(x,y)) throw CoordinatesOutOfBounds();
	
	if (isBlind && inBlindRange(x,y)) {
		return '?';
	} else if (cells[y][x]) {
		return cells[y][x]->getType();
	} else {
		return ' ';
	}
}

void Board::clearEffects() {
	isBlind = false;
	isHeavy = false;
}

void Board::makeBlind() {
	isBlind = true;
}

void Board::makeHeavy() {
	isHeavy = true;
}

void Board::promptSpecialAction() {
	std::cout << "ACTIVATE ONE OF THE FOLLOWING SPECIAL ACTIONS: blind, heavy, force [IJLTSZO]" << std::endl;
	std::string input = "";
	if (!(std::cin >> input)) {
		return;
	}
	if (input == "blind") {
		opp->makeBlind();
	} else if (input == "heavy") {
		opp->makeHeavy();
	} else if (input == "force") {
		char c;
		std::cin >> c;
		try {
			opp->changeFalling(c);
		} catch (InvalidCommand) {
			promptSpecialAction();
		}
	} else {
		promptSpecialAction();
	}
}

void Board::checkClears() {
	bool canClear = true;
	int numCleared = 0;
	int clearRow = -1;
	while (true) {
		for (int row = getHeight() - 1; row >= 0; --row) {
			canClear = true;
			clearRow = row;
			for (int col = 0; col < getWidth(); ++col) {
				if (!cellAt(col, row)) {
					canClear = false;
					break;
				}
			}
			if (canClear) {
				break;
			}
		}

		if (canClear) {
			for (int row = clearRow - 1; row >= 0; --row) {
				for (int col = 0; col < getWidth(); ++col) {
					if (!cellAt(col, row) || !cellAt(col, row)->isInBlock()) {
						replaceCell(col, row + 1, cellAt(col, row));
					}
				}
			}
			++numCleared;
		} else {
			break;
		}
	}
	if (numCleared != 0) {
			score += (numCleared + level) * (numCleared + level);
			highScore = score > highScore ? score : highScore;
			dryStreak = 0;
	} else {
		if (level >= 3) {
			++dryStreak;
		}
	}
	if (numCleared >= 2) {
		notifyObservers();
		promptSpecialAction();
	}
}