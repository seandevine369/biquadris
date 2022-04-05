#ifndef _GRAPHIC_DISPLAY_H_
#define _GRAPHIC_DISPLAY_H_

#include <memory>

#include "board.h"
#include "observer.h"
#include "window.h"

class GraphicDisplay : public Observer {
    Board *subject1;
	Board *subject2;
    std::shared_ptr<Xwindow> img;

    void printCharAt(char type, int x, int y);
    void printGrid(Board *subject, int xShift, int yShift);

    public:
    GraphicDisplay(Board *subject1, Board *subject2);
    ~GraphicDisplay();
    void notify() override;

};

#endif