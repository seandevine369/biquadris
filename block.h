#ifndef _BLOCK_H_
#define _BLOCK_H_

#include <memory>
#include <vector>
#include <string>
#include <utility>

class Block;
class Cell;

class Block {
	protected:
	bool onBoard;
	Board &board;
	std::vector<std::shared_ptr<Cell>> cells;

	void verifyOnBoard();
	bool canShift(int xShift, int yShift);
	void shiftCoords(int xShift, int yShift);

	public:
	Block(Board &b);
	virtual ~Block();
	void addToBoard();
	void removeFromBoard();
	bool shift(char dirn);
	void drop();
	std::string toString();
};

#endif
