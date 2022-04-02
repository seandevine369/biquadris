#ifndef _I_BLOCK_H_
#define _I_BLOCK_H_

#include <memory>
#include <vector>
#include <string>
#include <utility>

#include "board.h"
#include "block.h"

class Cell;

class IBlock : public Block {
	public:
	IBlock(Board &b);
};

#endif
