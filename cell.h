#ifndef _CELL_H_
#define _CELL_H_

#include "subject.h"

class Board;

class Cell {
	int xPos;
	int yPos;
	char type;
	Board &board;
	bool inBlock;

	public:
	Cell(int xPos, int yPos, char type, Board &b);
	bool canMove(int x, int y);
	void move(int x, int y);
	int getX();
	int getY();
	char getType();
	void removeFromBlock();
	bool isInBlock();
};

#endif
