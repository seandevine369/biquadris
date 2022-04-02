#ifndef _TEXT_DISPLAY_H_
#define _TEXT_DISPLAY_H_

#include <memory>

#include "board.h"
#include "observer.h"

class TextDisplay : public Observer {
	std::shared_ptr<Board> subject1;
	std::shared_ptr<Board> subject2;
	size_t boardGap;
	size_t space;

	public:
	TextDisplay(std::shared_ptr<Board> subject1, std::shared_ptr<Board> subject2, size_t boardGap, size_t space);
	~TextDisplay();
	void notify() override;
	void printGap();
	void printBorder();
	void printSubjRow(int subjNum, int row);
	void printSpace();
};

#endif
