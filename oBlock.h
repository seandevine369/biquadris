#ifndef _O_BLOCK_H_
#define _O_BLOCK_H_

#include <memory>
#include <vector>
#include <string>
#include <utility>

#include "board.h"
#include "block.h"

class Cell;

class OBlock : public Block {
	public:
	OBlock(Board &b);
};

#endif
