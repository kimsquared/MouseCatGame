SRCS = main.cpp $(wildcard src/*.cpp)

mouse_game: ${SRCS}
	g++ -std=c++17 -Iinclude -o mouse_game ${SRCS}

clean:
	rm -f mouse_game