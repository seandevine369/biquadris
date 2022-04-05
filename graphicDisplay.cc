#include <memory>
#include <sstream>
#include <algorithm>

#include "board.h"
#include "observer.h"
#include "window.h"
#include "graphicDisplay.h"

const int WIDTH = 10;
const int HEIGHT = 10;

const int XSHIFT = 1;
const int YSHIFT = 5;

GraphicDisplay::GraphicDisplay(std::shared_ptr<Board> subject1, std::shared_ptr<Board> subject2) 
    : subject1{subject1}, subject2{subject2}, img{nullptr} {}

GraphicDisplay::~GraphicDisplay() {
    if (subject1) {
        subject1->detach(this);
    }
	if (subject2) {
        subject2->detach(this);
    }
}

void GraphicDisplay::printCharAt(char type, int x, int y) {
    if (type == ' ') {
        img->fillRectangle(x, y, WIDTH, HEIGHT, Xwindow::Black);
    } else if (type == '?') {
        img->fillRectangle(x, y, WIDTH, HEIGHT, Xwindow::White);
    } else if (type == '*') {
        img->fillRectangle(x, y, WIDTH, HEIGHT, Xwindow::Brown);
    } else if (type == 'I') {
        img->fillRectangle(x, y, WIDTH, HEIGHT, Xwindow::Cyan);
    } else if (type == 'J') {
        img->fillRectangle(x, y, WIDTH, HEIGHT, Xwindow::Blue);
    } else if (type == 'L') {
        img->fillRectangle(x, y, WIDTH, HEIGHT, Xwindow::Orange);
    } else if (type == 'T') {
        img->fillRectangle(x, y, WIDTH, HEIGHT, Xwindow::Magenta);
    } else if (type == 'S') {
        img->fillRectangle(x, y, WIDTH, HEIGHT, Xwindow::Red);
    } else if (type == 'Z') {
        img->fillRectangle(x, y, WIDTH, HEIGHT, Xwindow::Green);
    } else if (type == 'O') {
        img->fillRectangle(x, y, WIDTH, HEIGHT, Xwindow::Yellow);
    }
}

void GraphicDisplay::printGrid(std::shared_ptr<Board> subject, int xShift, int yShift) {
    for (int row = 0; row < subject->getHeight(); ++row) {
		for (int col = 0; col < subject->getWidth(); ++col) {
            char type = subject->cellAtToString(col, row);
            printCharAt(type, WIDTH * (col + xShift), HEIGHT * (row + yShift));
        }
    }
}

void GraphicDisplay::notify() {
    int xLength = (2 * XSHIFT + subject1->getWidth() + subject2->getWidth() + 1) * WIDTH;
    int yLength = (2 * YSHIFT + std::max(subject1->getHeight(), subject2->getHeight())) * HEIGHT;
    img = std::make_shared<Xwindow>(xLength, yLength);

    const int XSHIFT = 1;
    const int YSHIFT = 5;

    std::string highScore = "HIGHSCORE: " + std::to_string(std::max(subject1->getHighScore(), subject2->getHighScore()));
    img->drawString(XSHIFT * WIDTH, (YSHIFT - 3) * HEIGHT, highScore);

    std::string score1 = "SCORE: " + std::to_string(subject1->getScore());
    std::string score2 = "SCORE: " + std::to_string(subject2->getScore());
    img->drawString(XSHIFT * WIDTH, (YSHIFT - 2) * HEIGHT, score1);
    img->drawString((XSHIFT + subject1->getWidth() + 1) * WIDTH, (YSHIFT - 2) * HEIGHT, score2);

    std::string level1 = "LEVEL: " + std::to_string(subject1->getLevel());
    std::string level2 = "LEVEL: " + std::to_string(subject2->getLevel());
    img->drawString(XSHIFT * WIDTH, (YSHIFT - 1) * HEIGHT, level1);
    img->drawString((XSHIFT + subject1->getWidth() + 1) * WIDTH, (YSHIFT - 1) * HEIGHT, level2);

    printGrid(subject1, XSHIFT, YSHIFT);
    printGrid(subject2, XSHIFT + subject1->getWidth() + 1, YSHIFT);

    img->drawString(XSHIFT * WIDTH, (YSHIFT + subject1->getHeight() + 1) * HEIGHT,"NEXT:");
    img->drawString((XSHIFT + subject1->getWidth() + 1) * WIDTH, (YSHIFT + subject1->getHeight() + 1) * HEIGHT,"NEXT:");

    std::string block1 = subject1->getNext()->toString();
	std::string block2 = subject2->getNext()->toString();

    std::istringstream stream1{block1};
	std::istringstream stream2{block2};
	std::string line1 = "";
	std::string line2 = "";

    int yDist = 0;
    while (std::getline(stream1, line1)) {
        int xDist = 0;
        char c;
        std::istringstream charStream{line1};
        while (charStream.get(c)) {
            if (c != ' ') {
                printCharAt(c, (XSHIFT + xDist) * WIDTH, (YSHIFT + subject1->getHeight() + 2 + yDist) * HEIGHT);
            }
            ++xDist;
        }
        ++yDist;
    }

    yDist = 0;
    while (std::getline(stream2, line2)) {
        int xDist = 0;
        char c;
        std::istringstream charStream{line2};
        while (charStream.get(c)) {
            if (c != ' ') {
                printCharAt(c, (XSHIFT + subject1->getWidth() + 1 + xDist) * WIDTH, (YSHIFT + subject1->getHeight() + 2 + yDist) * HEIGHT);
            }
            ++xDist;
        }
        ++yDist;
    }
}