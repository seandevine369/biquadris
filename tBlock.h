#ifndef _T_BLOCK_H_
#define _T_BLOCK_H_

#include <memory>
#include <vector>
#include <string>
#include <utility>

#include "board.h"
#include "block.h"

class Cell;

class TBlock : public Block {
	public:
	TBlock(Board &b);
};

#endif
