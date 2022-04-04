#include <memory>
#include <vector>
#include <string>
#include <utility>

#include "board.h"
#include "block.h"
#include "cell.h"
#include "errors.h"

Block::Edges::Edges(int minX, int maxX, int minY, int maxY) :
 minX{minX}, maxX{maxX}, minY{minY}, maxY{maxY} {}

Block::Block(Board &b) : onBoard{false}, isHeavy{false}, board{b} {}

Block::~Block() {
	for (std::shared_ptr<Cell> curr : cells) {
		curr->removeFromBlock();
	}
}

void Block::makeHeavy() {
	isHeavy = true;
}

void Block::addToBoard() {
	if (canShift(0,0)) {
		for (std::shared_ptr<Cell> curr : cells) {
			board.setCell(curr->getX(), curr->getY(), curr);
		}
		onBoard = true;
	} else {
		throw NoAddSpace();
	}
}

void Block::removeFromBoard() {
	for (std::shared_ptr<Cell> curr : cells) {
		board.removeCellAt(curr->getX(), curr->getY());
	}
	onBoard = false;
}

void Block::verifyOnBoard() {
	if (!onBoard) {
		throw Uninitialized();
	}
}

Block::Edges Block::getEdges() {
	if (cells.empty()) {
		throw NoCells();
	}

	int minX = (cells[0])->getX();
	int maxX = (cells[0])->getX();
	int minY = (cells[0])->getY();
	int maxY = (cells[0])->getY();

	for (std::shared_ptr<Cell> curr : cells) {
		minX = curr->getX() < minX ? curr->getX() : minX;
		maxX = curr->getX() > minX ? curr->getX() : maxX;
		minY = curr->getY() < minY ? curr->getY() : minY;
		maxY = curr->getY() > minY ? curr->getY() : maxY;
	}
	return Edges(minX, maxX, minY, maxY);
}

bool Block::canShift(int xShift, int yShift) {
	for (std::shared_ptr<Cell> curr : cells) {
			if (!curr->canMove(curr->getX() + xShift, curr->getY() + yShift)) {
				return false;
		}
	}
	return true;
}

void Block::shiftCoords(int xShift, int yShift) {
	for (std::shared_ptr<Cell> curr : cells) {
			curr->move(curr->getX() + xShift, curr->getY() + yShift);
	}
}

bool Block::shift(char dirn) {
	verifyOnBoard();

	int xShift = 0;
	int yShift = 0;
	bool success = false;
	if (dirn == 'l') {
		xShift = -1;
	} else if (dirn == 'r') {
		xShift = 1;
	} else if (dirn == 'd') {
		yShift = 1;
	} else {
		throw InvalidCommand();
	}

	if (canShift(xShift, yShift)) {
		removeFromBoard();
		shiftCoords(xShift, yShift);
		addToBoard();
		success = true;
	}
	if (dirn != 'd' && isHeavy) {
		shift('d');
	}
	return success;
}

bool Block::canRotate(bool cw) {
	Edges edges = getEdges();
	int minX = edges.minX;
	int maxX = edges.maxX;
	int minY = edges.minY;
	int maxY = edges.maxY;
	for (std::shared_ptr<Cell> curr : cells) {
		if (cw && !curr->canMove(maxY + minX - curr->getY(), maxY - maxX + curr->getX())) {
			return false;
		} else if (!curr->canMove(minX - minY + curr->getY(), maxY + minX - curr->getX())) {
			return false;
		}
	}
	return true;
}

void Block::rotateCoords(bool cw) {
	Edges edges = getEdges();
	int minX = edges.minX;
	int maxX = edges.maxX;
	int minY = edges.minY;
	int maxY = edges.maxY;	
	for (std::shared_ptr<Cell> curr : cells) {
		if (cw) {
			curr->move(maxY + minX - curr->getY(), maxY - maxX + curr->getX());
		} else {
			curr->move(minX - minY + curr->getY(), maxY + minX - curr->getX());
		}
	}
}

void Block::rotate(bool cw) {
	verifyOnBoard();
	if (canRotate(cw)) {
		removeFromBoard();
		rotateCoords(cw);
		addToBoard();
	}
	if (isHeavy) {
		shift('d');
	}
}

void Block::drop() {
	verifyOnBoard();
	bool success = true;
	while (success) {
		success = shift('d');
	}
}

std::string Block::toString() {
	Edges edges = getEdges();
	int minX = edges.minX;
	int maxX = edges.maxX;
	int minY = edges.minY;
	int maxY = edges.maxY;

	int width = maxX - minX + 1;
	int height = maxY - minY + 1;

	std::string blockString = "";

	for (int i = 0; i < height; ++i) {
		for (int j = 0; j < width; ++j) {
			blockString += " ";
		}
		blockString += "\n";
	}

	for (std::shared_ptr<Cell> curr : cells) {
		blockString[(curr->getY() - minY) * (width + 1) + (curr->getX() - minX)] = curr->getType();
	}

	return blockString;
}
