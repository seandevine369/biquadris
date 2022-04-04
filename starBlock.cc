#include <memory>
#include <vector>
#include <string>
#include <utility>

#include "board.h"
#include "block.h"
#include "starBlock.h"
#include "cell.h"
#include "errors.h"

StarBlock::StarBlock(Board &b) : Block{b} {
	std::shared_ptr<Cell> c = std::make_shared<Cell>(b.getWidth() / 2, b.getOverflowRows(), '*', b);
	cells.push_back(c);
}
