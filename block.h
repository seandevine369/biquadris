#ifndef _BLOCK_H_
#define _BLOCK_H_

#include <memory>
#include <vector>
#include <string>
#include <utility>

class Block;
class Cell;

class Block {
	struct Edges {
		int minX;
		int maxX;
		int minY;
		int maxY;
		Edges(int minX, int maxX, int minY, int maxY);
	};

	protected:
	bool onBoard;
	bool isHeavy;
	Board &board;
	std::vector<std::shared_ptr<Cell>> cells;

	void verifyOnBoard();
	Edges getEdges();
	bool canShift(int xShift, int yShift);
	void shiftCoords(int xShift, int yShift);
	bool canRotate(bool cw);
	void rotateCoords(bool cw);


	public:
	Block(Board &b);
	virtual ~Block();
	void makeHeavy();
	void addToBoard();
	void removeFromBoard();
	bool shift(char dirn);
	void rotate(bool cw);
	void drop();
	std::string toString();
};

#endif
