build: main.cpp
	g++ -Wall -Wextra -Werror -o renderer main.cpp
clean:
	rm -f renderer
