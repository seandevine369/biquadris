#ifndef _BOARD_H_
#define _BOARD_H_

#include <string>
#include <vector>
#include <iostream>
#include <fstream>

#include "cell.h"
#include "block.h"
#include "subject.h"
#include "observer.h"

class Block;

class Board : public Subject {
	const int WIDTH;
	const int HEIGHT;
	const int OVERFLOW_ROWS;
	bool isInitialized;
	bool isRandom;
	bool isBlind;
	bool isHeavy;
	int level;
	int score;
	int highScore;
	int dryStreak;
	std::shared_ptr<Board> opp;
	std::shared_ptr<Block> falling;
	std::shared_ptr<Block> next;
	std::vector<std::vector<std::shared_ptr<Cell>>> cells;
	std::ifstream scriptStream; 
	std::ifstream noRandomStream; 

	void setCell(int x, int y, std::shared_ptr<Cell> c);
	void replaceCell(int x, int y, std::shared_ptr<Cell> c);
	void removeCellAt(int x, int y);
	int capLevel(int n);
	void checkClears();
	void promptSpecialAction();
	std::shared_ptr<Block> nextBlockFromStream(std::ifstream &in);
	std::shared_ptr<Block> nextBlockL0();
	std::shared_ptr<Block> nextBlockL1();
	std::shared_ptr<Block> nextBlockL2();
	std::shared_ptr<Block> nextBlockL3();
	std::shared_ptr<Block> nextBlockL4();
	std::shared_ptr<Block> nextBlockNoRandom();
	std::shared_ptr<Block> nextBlock();
	bool inBlindRange(int x, int y);
	void clearEffects();

	public:
	Board(int width, int height, int overflowRows, int level, std::string scriptFile);
	void init(std::shared_ptr<Board> b);

	int getWidth();
	int getHeight();
	int getLevel();
	int getScore();
	int getHighScore();
	int getOverflowRows();
	std::shared_ptr<Block> getNext();
	std::shared_ptr<Cell> cellAt(int x, int y);
	char cellAtToString(int x, int y); 

	void setSeed(int seed);
	int getRandom(int start, int end);

	bool inRange(int x, int y);
	bool isOpenCellAt(int x, int y);

	void left();
	void right();
	bool down();
	void drop();
	void clockwise();
	void counterclockwise();
	void changeFalling(char type);
	void levelup();
	void leveldown();
	void restart();
	void makeBlind();
	void makeHeavy();
	void norandom(std::string fileName);
	void random();
	
	friend void Block::addToBoard();
	friend void Block::removeFromBoard();
};

#endif
