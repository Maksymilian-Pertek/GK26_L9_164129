LIBS=-lglfw -lGLEW
FRAMES=-framework OpenGL
HEADERS=$(shell find include -type f -iname '*.h*')
FILES=$(shell find src -type f -iname '*.cpp')
export CPATH=/opt/homebrew/include
export LIBRARY_PATH=/opt/homebrew/lib

build: $(FILES) $(HEADERS)
	c++ -o main $(FILES) $(FRAMES) $(LIBS) -Iglm -Iinclude -std=c++11

run: build
	./main