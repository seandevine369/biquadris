#include <memory>
#include <vector>
#include <string>
#include <utility>

#include "board.h"
#include "block.h"
#include "jBlock.h"
#include "cell.h"
#include "errors.h"

JBlock::JBlock(Board &b) : Block{b} {
	if (b.getOverflowRows() < 2) {
		throw InsufficientOverflow();
	}

	std::shared_ptr<Cell> cell = std::make_shared<Cell>(0, b.getOverflowRows() - 1, 'J', b);
	cells.push_back(cell);
	for (int i = 0; i < 3; ++i) {
		std::shared_ptr<Cell> c = std::make_shared<Cell>(i, b.getOverflowRows(), 'J', b);	
		cells.push_back(c);
	}
}
