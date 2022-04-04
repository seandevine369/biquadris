#ifndef _L_BLOCK_H_
#define _L_BLOCK_H_

#include <memory>
#include <vector>
#include <string>
#include <utility>

#include "board.h"
#include "block.h"

class Cell;

class LBlock : public Block {
	public:
	LBlock(Board &b);
};

#endif
