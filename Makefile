XX = g++
CXXFLAGS = -std=c++14 -Wall -MMD -g -Werror=vla
EXEC = biquadris 
OBJECTS = main.o subject.o observer.o board.o textDisplay.o block.o cell.o iBlock.o jBlock.o lBlock.o tBlock.o oBlock.o sBlock.o zBlock.o starBlock.o commandDB.o command.o
DEPENDS = ${OBJECTS:.o=.d}

${EXEC}: ${OBJECTS}
		${CXX} ${CXXFLAGS} ${OBJECTS} -o ${EXEC}

-include ${DEPENDS}

.PHONY: clean

clean:
		rm ${OBJECTS} ${EXEC} ${DEPENDS}
