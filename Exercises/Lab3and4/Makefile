CC=g++
FLAGS=-std=c++20 -w
INCLUDES=-I ../../GNUplot/
LIBS=-lboost_iostreams

.PHONY: all clean cleantarget

# First target is the default, so a bare `make` builds both executables
all: TestFiniteFunctions TestCustomFunctions

TestFiniteFunctions: TestFiniteFunctions.o FiniteFunctions.o
	@echo "Linking $@..."
	${CC} ${FLAGS} $^ ${LIBS} -o $@


TestCustomFunctions: TestCustomFunctions.o CustomFunctions.o FiniteFunctions.o
	@echo "Linking $@..."
	${CC} ${FLAGS} $^ ${LIBS} -o $@


%.o: %.cxx
	${CC} ${FLAGS} ${INCLUDES} -c $< -o $@

# Header dependencies, so editing a header triggers a rebuild
FiniteFunctions.o:       FiniteFunctions.h
CustomFunctions.o:       CustomFunctions.h FiniteFunctions.h
TestFiniteFunctions.o:   FiniteFunctions.h
TestCustomFunctions.o:   CustomFunctions.h FiniteFunctions.h


clean: # Remove object files and emacs backups
	@rm -f *.o *~

cleantarget: # Remove executables
	@rm -f TestFiniteFunctions TestCustomFunctions