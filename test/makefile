all:midiscore_exe

clean:
	rm testrunner.exe *.o ../source/*.o ../midifile/src/*.o

run:
	./testrunner.exe


CC=clang++

WARNINGS=-Wall

INCLUDES=\
  -I../source -I../midifile/include

CFLAGS=-c $(WARNINGS) $(INCLUDES) -std=c++20 -O0 -fsanitize=address -g -glldb

LDFLAGS=-fsanitize=address -g -glldb

SOURCES=$(filter-out ../source/main.cpp, $(wildcard ../midifile/src/*.cpp) $(wildcard ../source/*.cpp) $(wildcard *.cpp))

OBJECTS=$(SOURCES:.cpp=.o)
EXECUTABLE=testrunner.exe

midiscore_exe: $(SOURCES) $(EXECUTABLE)

$(EXECUTABLE): $(OBJECTS)
	$(CC) $(LDFLAGS) $(OBJECTS) -o $@

.cpp.o:
	$(CC) $(CFLAGS) $< -o $@

