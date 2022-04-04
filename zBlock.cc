#include <memory>
#include <vector>
#include <string>
#include <utility>

#include "board.h"
#include "block.h"
#include "zBlock.h"
#include "cell.h"
#include "errors.h"

ZBlock::ZBlock(Board &b) : Block{b} {
	if (b.getOverflowRows() < 2) {
		throw InsufficientOverflow();
	}
	for (int i = 1; i < 3; ++i) {
		std::shared_ptr<Cell> c = std::make_shared<Cell>(i, b.getOverflowRows(), 'Z', b);	
		cells.push_back(c);
	}
	for (int i = 0; i < 2; ++i) {
		std::shared_ptr<Cell> c = std::make_shared<Cell>(i, b.getOverflowRows() - 1, 'Z', b);	
		cells.push_back(c);
	}
}
