lexer: main.cpp
	g++ -std=c++17 -Wall -Wextra main.cpp -o lexer
test: lexer
	./lexer sum.c | grep -q KEYWORD
	./lexer sum.c | grep -q "<="
	@echo All tests passed
