#ifndef _J_BLOCK_H_
#define _J_BLOCK_H_

#include <memory>
#include <vector>
#include <string>
#include <utility>

#include "board.h"
#include "block.h"

class Cell;

class JBlock : public Block {
	public:
	JBlock(Board &b);
};

#endif
