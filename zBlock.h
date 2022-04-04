#ifndef _Z_BLOCK_H_
#define _Z_BLOCK_H_

#include <memory>
#include <vector>
#include <string>
#include <utility>

#include "board.h"
#include "block.h"

class Cell;

class ZBlock : public Block {
	public:
	ZBlock(Board &b);
};

#endif
