all:
	g++ -o test main.cpp tokenizer.cpp parser.cpp executor.cpp -Wall -Werror -Wextra -std=c++23
