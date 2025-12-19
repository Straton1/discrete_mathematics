#pragma once
#include "Token.h"
#include <cctype>
#include <string>
#include <sstream>
using namespace std;

class Scanner {
  private:
    string input;
    int totalTokens = 0;
    int line = 0;

  public:

    Scanner(const string& input) : input(input) { }

    Token scanToken() {
      TokenType type;
      string value;
      while (isspace(input.at(0))) {
	input = input.substr(1);
      }
      if (input.at(0) == ',') {
	type = COMMA;
        value = ",";
	input.substr(1);
      }
      if (input.at(0) == '\n') {
	line++;
      }
      return Token(type, value, line);
    }

};
