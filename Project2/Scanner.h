#pragma once
#include "Token.h"
#include <cctype>
#include <string>
#include <sstream>
using namespace std;

// Scanner.h
// Simple lexical scanner for the course project. It reads the input string
// and produces Token objects representing punctuation, identifiers, strings,
// comments, and other token types used by the parser/interpreter.

class Scanner {
  private:
    // Track current line number for tokens
    int line = 1;

  public:

    // The remaining input to be tokenized. Methods will consume from the front.
    string input;

    // Construct a Scanner with the entire input text
    Scanner(const string& input) : input(input) { }

    // Factory methods to produce specific token types. They do not consume input;
    // the caller is responsible for advancing the input string after calling.
    Token comma() {
      TokenType type  = COMMA;
      string value = ",";
      return Token(type, value, line);
    }

    Token period() {
      TokenType type = PERIOD;
      string value = ".";
      return Token(type, value, line);
    }

    Token q_mark() {
      TokenType type = Q_MARK;
      string value = "?";
      return Token(type, value, line);
    }

    Token left_paren() {
      TokenType type = LEFT_PAREN;
      string value = "(";
      return Token(type, value, line);
    }

    Token right_paren() {
      TokenType type = RIGHT_PAREN;
      string value = ")";
      return Token(type, value, line);
    }

    Token colon() {
      TokenType type = COLON;
      string value = ":";
      return Token(type, value, line);
    }

    Token colon_dash() {
      TokenType type = COLON_DASH;
      string value = ":-";
      return Token(type, value, line);
    }

    Token multiply() {
      TokenType type = MULTIPLY;
      string value = "*";
      return Token(type, value, line);
    }

    Token add() {
      TokenType type = ADD;
      string value = "+";
      return Token(type, value, line);
    }

    Token schemes() {
      TokenType type = SCHEMES;
      string value = "Schemes";
      return Token(type, value, line);
    }

    Token facts() {
      TokenType type = FACTS;
      string value = "Facts";
      return Token(type, value, line);
    }

    Token rules() {
      TokenType type = RULES;
      string value = "Rules";
      return Token(type, value, line);
    }

    Token queries() {
      TokenType type = QUERIES;
      string value = "Queries";
      return Token(type, value, line);
    }

    Token id(string str) {
      TokenType type = ID;
      string value = str;
      return Token(type, value, line);
    }

    Token stringToken(string str) {
      TokenType type = STRING;
      string value = str;
      return Token(type, value, line);
    }

    Token comment(string str) {
      TokenType type = COMMENT;
      string value = str;
      return Token(type, value, line);
    }

    Token undefined(string str) {
      TokenType type = UNDEFINED;
      string value = str;
      return Token(type, value, line);
    }

    Token end() {
      TokenType type = END;
      string value = "";
      return Token(type, value, line);
    }

    // Consumes and skips whitespace characters (spaces, tabs, newlines).
    // Updates the line counter when a newline is encountered.
    void checkforwhitespace() {
      while (!input.empty() && isspace(input.at(0))) {
        if (input.at(0) == '\n') {
          line++;
        }
        input = input.substr(1);
      }
    }

    // scanToken: identify and return the next Token from input.
    // This function only adds comments and does not modify tokenization logic.
    Token scanToken() {
      Token currentToken = end();
      checkforwhitespace();
      if (input.length() == 0) {
        currentToken = end();
        return currentToken;
      }
      // Single-character tokens
      if (input.at(0) == ',') {
        currentToken = comma();
        input = input.substr(1);
        return currentToken;
      }
      if (input.at(0) == '.') {
        currentToken = period();
        input = input.substr(1);
        return currentToken;
      }
      if (input.at(0) == '?') {
        currentToken = q_mark();
        input = input.substr(1);
        return currentToken;
      }
      if (input.at(0) == '(') {
        currentToken = left_paren();
        input = input.substr(1);
        return currentToken;
      }
      if (input.at(0) == ')') {
        currentToken = right_paren();
        input = input.substr(1);
        return currentToken;
      }
      if (input.at(0) == ':') {
        // Either COLON or COLON_DASH depending on next char
        if (input.size() > 1 && input.at(1) == '-') {
          currentToken = colon_dash();
          input = input.substr(1);
        }
        else {
          currentToken = colon();
        }
        input = input.substr(1);
        return currentToken;
      }
      if (input.at(0) == '*') {
        currentToken = multiply();
        input = input.substr(1);
        return currentToken;
      }
      if (input.at(0) == '+') {
        currentToken = add();
        input = input.substr(1);
        return currentToken;
      }
      // Keywords: Schemes, Facts, Rules, Queries. Ensure they are not part of a longer identifier.
      if (input.size() >= 7 && (input.at(0) == 'S') && (input.at(1) == 'c') && (input.at(2) == 'h') && (input.at(3) == 'e') && (input.at(4) == 'm') && (input.at(5) == 'e') && (input.at(6) == 's') && !(input.size() > 7 && isalpha(input.at(7)))) {
        currentToken = schemes();
        input = input.substr(7);
        return currentToken;
      }
      if (input.size() >= 5 && (input.at(0) == 'F') && (input.at(1) == 'a') && (input.at(2) == 'c') && (input.at(3) == 't') && (input.at(4) == 's') && !(input.size() > 5 && isalpha(input.at(5)))) {
        currentToken = facts();
        input = input.substr(5);
        return currentToken;
      }
      if (input.size() >= 5 && (input.at(0) == 'R') && (input.at(1) == 'u') && (input.at(2) == 'l') && (input.at(3) == 'e') && (input.at(4) == 's') && !(input.size() > 5 && isalpha(input.at(5)))) {
        currentToken = rules();
        input = input.substr(5);
        return currentToken;
      }
      if (input.size() >= 7 && (input.at(0) == 'Q') && (input.at(1) == 'u') && (input.at(2) == 'e') && (input.at(3) == 'r') && (input.at(4) == 'i') && (input.at(5) == 'e') && (input.at(6) == 's') && !(input.size() > 7 && isalpha(input.at(7)))) {
        currentToken = queries();
        input = input.substr(7);
        return currentToken;
      }
      // Identifier: starts with a letter and continues with letters or digits
      if (isalpha(input.at(0))) {
        int i = 1;
        string iden(1, input.at(0));
        while (i < (int)input.size() && (isalpha(input.at(i)) || isdigit(input.at(i)))) {
          char nextchar = input.at(i);
          iden.push_back(nextchar);
          i++;
        }
        currentToken = id(iden);
        input = input.substr(i);
        return currentToken;
      }
      // String literal: begins with a single quote '
      if (input.at(0) == '\'') {
        long unsigned int i = 1;
        string tok(1, input.at(0));
        int templine = line;
        while (i < input.size() && input.at(i) != '\'') {
          char nextchar = input.at(i);
          tok.push_back(nextchar);
          i++;
          if (nextchar == '\n') {
            templine++;
          }
          if (tok.size() == input.size()) {
            // Unterminated string: produce UNDEFINED token and consume all input
            currentToken = undefined(tok);
            input = "";
            line = templine;
            return currentToken;
          }
        }
        // Include the closing quote
        if (i < input.size()) {
          tok.push_back('\'');
          currentToken = stringToken(tok);
          input = input.substr(i+1);
          line = templine;
          return currentToken;
        } else {
          // Defensive fallback: if loop terminated because i >= size, treat as undefined
          currentToken = undefined(tok);
          input = "";
          line = templine;
          return currentToken;
        }
      }
      // Comment starting with '#': read until end of line
      if (input.at(0) == '#') {
        long unsigned int i = 1;
        string tok(1, '#');
        while (i < input.size() && input.at(i) != '\n') {
          char nextchar = input.at(i);
          tok.push_back(nextchar);
          i++;
        }
        currentToken = comment(tok);
        // consume the comment. If we stopped at a newline, leave the newline for the next scan to handle line increment
        input = input.substr(i);
        return currentToken;
      }
      // Any other single character is an undefined token
      string utok(1, input.at(0));
      input = input.substr(1);
      currentToken = undefined(utok);
      return currentToken;
    }

};
