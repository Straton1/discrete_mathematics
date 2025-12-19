#pragma once
#include <sstream>
#include <string>
#include <iostream>

using namespace std;

enum TokenType { 
  COMMA, PERIOD, Q_MARK, LEFT_PAREN, RIGHT_PAREN, COLON, COLON_DASH, MULTIPLY,
  ADD, SCHEMES, FACTS, RULES, QUERIES, ID, STRING, COMMENT, UNIDENTIFIED, END
};

class Token {

  private:

    TokenType type;
    string value;
    int line;

  public:

    Token(TokenType type, string value, int line) : type(type), value(value), line(line) { }

    string typeName(TokenType type) const {
      if (type == COMMA) {
	return "COMMA";
      }
      if (type == PERIOD) {
	return "PERIOD";
      }
      if (type == Q_MARK) {
	return "Q_MARK";
      }
      if (type == LEFT_PAREN) {
	return "LEFT_PAREN";
      }
      if (type == RIGHT_PAREN) {
	return "RIGHT_PAREN";
      }
      if (type == COLON) {
	return "COLON";
      }
      if (type == COLON_DASH) {
	return "COLON_DASH";
      }
      if (type == MULTIPLY) {
	return "MULTIPLY";
      }
      if (type == ADD) {
	return "ADD";
      }
      if (type == SCHEMES) {
	return "SCHEMES";
      }
      if (type == FACTS) {
	return "FACTS";
      }
      if (type == RULES) {
	return "RULES";
      }
      if (type == QUERIES) {
	return "QUERIES";
      }
      if (type == ID) {
	return "ID";
      }
      if (type == STRING) {
	return "STRING";
      }
      if (type == COMMENT) {
	return "COMMENT";
      }
      if (type == UNIDENTIFIED) {
	return "UNIDENTIFIED";
      }
      if (type == END) {
	return "END";
      }
      return "ERROR: invalid TokenType";
    }

    string toString() const {
      stringstream out;
      out << "(" << typeName(type) << "," << "\"" << value << "\"" << "," << line << ")";
      return out.str();
    }

};
