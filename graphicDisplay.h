#ifndef _GRAPHIC_DISPLAY_H_
#define _GRAPHIC_DISPLAY_H_

#include <memory>

#include "board.h"
#include "observer.h"
#include "window.h"

class GraphicDisplay : public Observer {
    std::shared_ptr<Board> subject1;
	std::shared_ptr<Board> subject2;
    std::shared_ptr<Xwindow> img;

    void printCharAt(char type, int x, int y);
    void printGrid(std::shared_ptr<Board> subject, int xShift, int yShift);

    public:
    GraphicDisplay(std::shared_ptr<Board> subject1, std::shared_ptr<Board> subject2);
    ~GraphicDisplay();
    void notify() override;

};

#endif