#include <memory>
#include <vector>
#include <string>
#include <utility>

#include "board.h"
#include "block.h"
#include "iBlock.h"
#include "cell.h"
#include "errors.h"

IBlock::IBlock(Board &b) : Block{b} {
	if (b.getOverflowRows() < 3) {
		throw InsufficientOverflow();
	}
	for (int i = 0; i < 4; ++i) {
		std::shared_ptr<Cell> c = std::make_shared<Cell>(i, b.getOverflowRows(), 'I', b);	
		cells.push_back(c);
	}
}
