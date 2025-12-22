#pragma once
// Prevents multiple inclusion of this header file during compilation

#include <sstream>   // Used for building formatted strings (toString)
#include <string>    // Used for token values and type names
#include <iostream>  // Included for potential debugging/output

using namespace std;

// Enum representing all possible token types that can be produced by the lexer
// These correspond to punctuation, keywords, identifiers, and special cases
enum TokenType { 
  COMMA, PERIOD, Q_MARK, LEFT_PAREN, RIGHT_PAREN,
  COLON, COLON_DASH, MULTIPLY, ADD,
  SCHEMES, FACTS, RULES, QUERIES,
  ID, STRING, COMMENT, UNDEFINED, END
};

// The Token class represents a single lexical token produced during scanning.
// Each token has a type, a string value, and the line number it appeared on.
class Token {

  private:
    // The literal text value of the token (e.g., ",", "Schemes", "abc")
    string value;

    // The line number in the input file where this token was found
    int line;

  public:
    // The type of the token (from the TokenType enum)
    TokenType type;

    // Constructor initializes a token with its type, value, and line number
    Token(TokenType type, string value, int line)
      : type(type), value(value), line(line) { }

    // Converts a TokenType enum value into its corresponding string name
    // Used primarily for formatted output and debugging
    string typeName(TokenType type) const {
      if (type == COMMA)       return "COMMA";
      if (type == PERIOD)     return "PERIOD";
      if (type == Q_MARK)     return "Q_MARK";
      if (type == LEFT_PAREN) return "LEFT_PAREN";
      if (type == RIGHT_PAREN)return "RIGHT_PAREN";
      if (type == COLON)      return "COLON";
      if (type == COLON_DASH) return "COLON_DASH";
      if (type == MULTIPLY)   return "MULTIPLY";
      if (type == ADD)        return "ADD";
      if (type == SCHEMES)    return "SCHEMES";
      if (type == FACTS)      return "FACTS";
      if (type == RULES)      return "RULES";
      if (type == QUERIES)    return "QUERIES";
      if (type == ID)         return "ID";
      if (type == STRING)     return "STRING";
      if (type == COMMENT)    return "COMMENT";
      if (type == UNDEFINED)  return "UNDEFINED";
      if (type == END)        return "END";

      // Fallback in case an invalid TokenType is encountered
      return "ERROR: invalid TokenType";
    }

    // Returns a formatted string representation of the token
    // Format: (TYPE,"value",line)
    // Example: (ID,"name",3)
    string toString() const {
      stringstream out;
      out << "("
          << typeName(type) << ","
          << "\"" << value << "\"" << ","
          << line
          << ")";
      return out.str();
    }
};
