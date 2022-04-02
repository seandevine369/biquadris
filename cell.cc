#include "board.h"
#include "cell.h"
#include "errors.h"


Cell::Cell(int xPos, int yPos, char type, Board &b) : xPos{xPos}, yPos{yPos}, type{type}, board{b}, inBlock{true} {}

bool Cell::canMove(int x, int y) {
	if (board.inRange(x,y) && board.isOpenCellAt(x, y)) {
		return true;
	}
	return false;
}

void Cell::move(int x, int y) {
	xPos = x;
	yPos = y;
}

int Cell::getX() {
	return xPos;
}

int Cell::getY() {
	return yPos;
}

char Cell::getType() {
	return type;
}

void Cell::removeFromBlock() {
	if (inBlock) {
		inBlock = false;
	} else {
		throw CellAlreadyRemoved();
	}
}

bool Cell::isInBlock() {
	return inBlock;
}