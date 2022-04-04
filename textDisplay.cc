#include <memory>
#include <iostream>
#include <iomanip>
#include <algorithm>
#include <sstream>

#include "textDisplay.h"
#include "board.h"
#include "observer.h"

TextDisplay::TextDisplay(std::shared_ptr<Board> subject1, std::shared_ptr<Board> subject2, size_t boardGap, size_t space) : 
	subject1{subject1}, subject2{subject2}, boardGap{boardGap}, space{space} {}

TextDisplay::~TextDisplay() {
	subject1->detach(this);
	subject2->detach(this);
}

void TextDisplay::printGap() {
	for (size_t i = 0; i < boardGap; ++i) {
		std::cout << " ";
	}
}

void TextDisplay::printBorder() {
	for (int i = 0; i < subject1->getWidth(); ++i) {
		std::cout << "-";
	}

	printGap();

	for (int i = 0; i < subject2->getWidth(); ++i) {
		std::cout << "-";
	}

	std::cout << std::endl;
}

void TextDisplay::printSubjRow(int subjNum, int row) {
	std::shared_ptr<Board> subject = subjNum == 1 ? subject1 : subject2;
	if (row < -1) {
		for (int i = 0; i < subject->getWidth(); ++i) {
			std::cout << " ";
		}

	} else if (row == -1) {
		printBorder();
	} else {
		for (int i = 0; i < subject->getWidth(); ++i) {
			if (subject->cellAt(i, row)) {
				std::cout << subject->cellAt(i, row)->getType();
			} else {
				std::cout << " ";
			}
		}
	}
}

void TextDisplay::printSpace() {
	for (size_t i = 0; i < space; ++i) {
		std::cout << std::endl;
	}
}

void TextDisplay::notify() {
	printSpace();

	std::cout << "HIGH SCORE: " << std::max(subject1->getHighScore(), subject2->getHighScore()) << std::endl;

	std::string level = "Level:";
	size_t zero = 0;
	std::cout << level << std::setw(std::max(zero, subject1->getWidth() - level.size())) << subject1->getLevel();
	printGap();
	std::cout << level << std::setw(std::max(zero, subject2->getWidth() - level.size())) << subject2->getLevel() << std::endl;

	std::string score = "Score:";
	std::cout << score << std::setw(std::max(zero, subject1->getWidth() - score.size())) << subject1->getScore();
	printGap();
	std::cout << score << std::setw(std::max(zero, subject2->getWidth() - score.size())) << subject2->getScore() << std::endl;

	printBorder();

	int height1 = subject1->getHeight();
	int height2 = subject2->getHeight();
	int idx1 = height1 >= height2 ? 0 : height1 - height2;
	int idx2 = height2 >= height1 ? 0 : height2 - height1;
	for (int i = 0; i < std::max(height1, height2); ++i) {
		printSubjRow(1, idx1);
		printGap();
		printSubjRow(2, idx2);
		std::cout << std::endl;

		++idx1;
		++idx2;
	}

	printBorder();

	std::string block1 = subject1->getNext()->toString();
	std::string block2 = subject2->getNext()->toString();

	std::string next = "Next:";
	std::cout << next;
	for (size_t i = 0; i < std::max((subject1->getWidth() - next.size()), zero); ++i) {
		std::cout << " ";
	}
	printGap();
	std::cout << next;
	for (size_t i = 0; i < std::max((subject2->getWidth() - next.size()), zero); ++i) {
		std::cout << " ";
	}
	std::cout << std::endl;

	std::istringstream stream1{block1};
	std::istringstream stream2{block2};
	std::string line1 = "";
	std::string line2 = "";

	bool next1 = false;
	bool next2 = false;
	if (getline(stream1, line1)) {
		next1 = true;
	} else {
		line1 = "";
	}
	if (getline(stream2, line2)) {
		next2 = true;
	} else {
		line2 = "";
	}

	while (next1 || next2) {
		std::cout << line1;
		for (size_t i = 0; i < subject1->getWidth() - line1.size(); ++i) {
			std::cout << " ";
		}
		printGap();

		std::cout << line2 << std::endl;

		next1 = false;
		next2 = false;
		if (getline(stream1, line1)) {
			next1 = true;
		} else {
			line1 = "";
		}
		if (getline(stream2, line2)) {
			next2 = true;
		} else {
			line2 = "";
		}
	}
}
