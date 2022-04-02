#include <string>
#include <vector>
#include <iostream>
#include <sstream>
#include <map>

#include "board.h"
#include "cell.h"
#include "block.h"
#include "iBlock.h"
#include "errors.h"

Board::Board(int width, int height, int level, int overflowRows) : 
	WIDTH{width}, HEIGHT{height}, level{level}, score{0}, overflowRows{overflowRows}, isInitialized{false},
	falling{nullptr}, next{nullptr}, opp{nullptr} {
	for (int row = 0; row < height; ++row) {
		std::vector<std::shared_ptr<Cell>> currRow;
		for (int col = 0; col < width; ++col) {
			currRow.emplace_back(nullptr);
		}
		cells.push_back(currRow);
	}
	
	commands["left"] = 0;
	commands["right"] = 1;
	commands["down"] = 2;
	commands["clockwise"] = 3;
	commands["counterclockwise"] = 4;
	commands["drop"] = 5;
	commands["levelup"] = 6;
	commands["leveldown"] = 7;
	commands["norandom"] = 8;
	commands["random"] = 9;
	commands["sequence"] = 10;
	commands["restart"] = 11;
	commands["I"] = 12;
	commands["J"] = 13;
	commands["L"] = 14;
	commands["O"] = 15;
	commands["S"] = 16;
	commands["Z"] = 17;
	commands["T"] = 18;
}

void Board::init(std::shared_ptr<Board> b) {
	opp = b;
	falling = nextBlock();
	falling->addToBoard();
	next = nextBlock();
	isInitialized = true;
}

void Board::left() {
	falling->shift('l');
}

void Board::right() {
	falling->shift('r');
}

void Board::down() {
	falling->shift('d');
}

void Board::drop() {
	falling->drop();
	falling = next;
	falling->addToBoard();
	next = nextBlock();
	checkClears();
}

std::shared_ptr<Block> Board::nextBlock() {
	std::shared_ptr<Block> b = std::make_shared<IBlock>(*this);
	return b;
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

std::shared_ptr<Block> Board::getNext() {
	return next;
}

int Board::getOverflowRows() {
	return overflowRows;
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

void Board::removeCellAt(int x, int y) {
	if (!inRange(x,y)) throw CoordinatesOutOfBounds();
	cells[y][x] = nullptr;
}

void Board::checkClears() {
	bool canClear = true;
	int numCleared = 0;
	while (true) {
		for (int col = 0; col < getWidth(); ++col) {
			if (!cellAt(col, getHeight() - 1)) {
				canClear = false;
				break;
			}
		}

		if (canClear) {
			for (int row = getHeight() - 2; row >= 0; --row) {
				for (int col = 0; col < getWidth(); ++col) {
					if (!cellAt(col, row) || !cellAt(col, row)->isInBlock()) {
						setCell(col, row + 1, cellAt(col, row));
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
	}
}