#ifndef _S_BLOCK_H_
#define _S_BLOCK_H_

#include <memory>
#include <vector>
#include <string>
#include <utility>

#include "board.h"
#include "block.h"

class Cell;

class SBlock : public Block {
	public:
	SBlock(Board &b);
};

#endif
