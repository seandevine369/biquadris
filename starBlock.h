#ifndef _STAR_BLOCK_H_
#define _STAR_BLOCK_H_

#include <memory>
#include <vector>
#include <string>
#include <utility>

#include "board.h"
#include "block.h"

class Cell;

class StarBlock : public Block {
	public:
	StarBlock(Board &b);
};

#endif
