#include <vector>
#include <string>
#include "Token.h"

using namespace std;

class Parser {

  private:

    vector<Token> tokens;

  public:

    Parser(const vector<Token>& tokens) : tokens(tokens) { }

    TokenType tokenType() const {
      return tokens.at(0).type;
    }

    void advanceToken() {
      tokens.erase(tokens.begin());
    }

    void throwError(string errorType) {
      cout << "error: " << errorType << endl;
    }

    void match(TokenType t) {
      cout << "match: " << t << endl; // comment this line out later
      if (t == tokenType()) {
	advanceToken();
      }
      else {
	cout << "Syntax Error: " << "expecting: " <<  t << "... read: " << tokenType() << endl;
      }
    }

    void idList() {
      if (tokenType() == COMMA) {
	match(COMMA);
	match(ID);
	idList();
      }
      else {
	// lambda
      }
    }

    void scheme() {
      if (tokenType() == ID) {
	match(ID);
	match(LEFT_PAREN);
	match(ID);
	idList();
	match(RIGHT_PAREN);
      }
      else {
	//lambda
      }
    }
};
