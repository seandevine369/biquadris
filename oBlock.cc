#include <memory>
#include <vector>
#include <string>
#include <utility>

#include "board.h"
#include "block.h"
#include "oBlock.h"
#include "cell.h"
#include "errors.h"

OBlock::OBlock(Board &b) : Block{b} {
	if (b.getOverflowRows() < 1) {
		throw InsufficientOverflow();
	}
	for (int i = 0; i < 2; ++i) {
		std::shared_ptr<Cell> c = std::make_shared<Cell>(i, b.getOverflowRows(), 'O', b);	
		cells.push_back(c);
	}
	for (int i = 0; i < 2; ++i) {
		std::shared_ptr<Cell> c = std::make_shared<Cell>(i, b.getOverflowRows() - 1, 'O', b);	
		cells.push_back(c);
	}
}
