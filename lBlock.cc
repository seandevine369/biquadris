#include <memory>
#include <vector>
#include <string>
#include <utility>

#include "board.h"
#include "block.h"
#include "lBlock.h"
#include "cell.h"
#include "errors.h"

LBlock::LBlock(Board &b) : Block{b} {
	if (b.getOverflowRows() < 2) {
		throw InsufficientOverflow();
	}

	std::shared_ptr<Cell> cell = std::make_shared<Cell>(2, b.getOverflowRows() - 1, 'L', b);
	cells.push_back(cell);
	for (int i = 0; i < 3; ++i) {
		std::shared_ptr<Cell> c = std::make_shared<Cell>(i, b.getOverflowRows(), 'L', b);	
		cells.push_back(c);
	}
}
