build: main.cpp
	g++ -Wall -Wextra -Werror -O3 -o renderer main.cpp utils.cpp
clean:
	rm -f renderer
