#ifndef _BOARD_H_
#define _BOARD_H_

#include <map>
#include <string>
#include <vector>
#include <iostream>

#include "cell.h"
#include "block.h"
#include "subject.h"
#include "observer.h"

class Block;

class Board : public Subject {
	const int WIDTH;
	const int HEIGHT;
	bool isInitialized;
	int level;
	int score;
	int overflowRows;
	std::shared_ptr<Board> opp;
	std::shared_ptr<Block> falling;
	std::shared_ptr<Block> next;
	std::vector<std::vector<std::shared_ptr<Cell>>> cells;
	std::map<std::string, int> commands;

	void setCell(int x, int y, std::shared_ptr<Cell> c);
	void removeCellAt(int x, int y);
	std::shared_ptr<Block> nextBlock();

	public:
	Board(int width, int height, int level, int overflowRows);
	void init(std::shared_ptr<Board> b);

	int getWidth();
	int getHeight();
	int getLevel();
	int getScore();
	int getOverflowRows();
	std::shared_ptr<Block> getNext();
	std::shared_ptr<Cell> cellAt(int x, int y);
	
	bool inRange(int x, int y);
	bool isOpenCellAt(int x, int y);

	void checkClears();
	void left();
	void right();
	void down();
	void drop();

	friend void Block::addToBoard();
	friend void Block::removeFromBoard();
};

#endif
