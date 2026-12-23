#include <cctype>
#include <fstream>
#include <iostream>
#include <iterator>
#include <set>
#include <string>

// Tokenizes a small C-like language and prints: line  type  lexeme
int main(int argc, char** argv) {
    if (argc != 2) { std::cerr << "usage: lexer <file>\n"; return 2; }
    std::ifstream in(argv[1]);
    if (!in) { std::cerr << "cannot open " << argv[1] << "\n"; return 2; }
    const std::string s((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
    const std::set<std::string> keywords{"int", "float", "char", "if", "else", "while", "for", "return", "void"};
    const std::set<std::string> twoChar{"==", "!=", "<=", ">=", "&&", "||", "++", "--", "+=", "-="};
    const std::string oneChar = "+-*/%=<>!&|", punct = "(){}[];,";
    std::size_t i = 0;
    int line = 1, errors = 0;
    auto at = [&](std::size_t p) { return p < s.size() ? s[p] : '\0'; };
    auto emit = [&](const char* type, const std::string& text) {
        std::cout << line << "\t" << type << "\t" << text << "\n";
    };
    auto isDigit = [&](std::size_t p) { return std::isdigit(static_cast<unsigned char>(at(p))) != 0; };
    auto isWord = [&](std::size_t p) {
        return std::isalnum(static_cast<unsigned char>(at(p))) != 0 || at(p) == '_';
    };
    while (i < s.size()) {
        const char c = s[i];
        const std::size_t start = i;
        if (c == '\n') { ++line; ++i; }
        else if (std::isspace(static_cast<unsigned char>(c))) ++i;
        else if (c == '/' && at(i + 1) == '/') { while (i < s.size() && s[i] != '\n') ++i; }
        else if (c == '/' && at(i + 1) == '*') {
            const std::size_t end = s.find("*/", i + 2);
            if (end == std::string::npos) { emit("ERROR", "unterminated comment"); ++errors; break; }
            for (; i < end + 2; ++i) if (s[i] == '\n') ++line;
        }
        else if (isDigit(i)) {
            while (isDigit(i)) ++i;
            if (at(i) == '.' && isDigit(i + 1)) { ++i; while (isDigit(i)) ++i; }
            emit("NUMBER", s.substr(start, i - start));
        }
        else if (isWord(i)) {
            while (isWord(i)) ++i;
            const std::string w = s.substr(start, i - start);
            emit(keywords.count(w) ? "KEYWORD" : "IDENTIFIER", w);
        }
        else if (c == '"') {
            ++i;
            while (i < s.size() && s[i] != '"' && s[i] != '\n') i += (s[i] == '\\') ? 2 : 1;
            if (at(i) != '"') { emit("ERROR", "unterminated string"); ++errors; continue; }
            ++i;
            emit("STRING", s.substr(start, i - start));
        }
        else if (twoChar.count(s.substr(i, 2))) { emit("OPERATOR", s.substr(i, 2)); i += 2; }
        else if (oneChar.find(c) != std::string::npos) { emit("OPERATOR", std::string(1, c)); ++i; }
        else if (punct.find(c) != std::string::npos) { emit("PUNCT", std::string(1, c)); ++i; }
        else { emit("ERROR", std::string(1, c)); ++errors; ++i; }
    }
    return errors ? 1 : 0;
}
