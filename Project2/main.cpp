#include "Scanner.h"
#include "Parser.h"
#include <fstream>
#include <sstream>
#include <string>
using namespace std;

    vector<Token> makeTokenList(string infile) {
      vector<Token> outlist;
      ifstream in;
      in.open(infile);
      stringstream ss;
      ss << in.rdbuf();
      string input = ss.str();
      Scanner s = Scanner(input);
      int totalTokens = 0;
      while (s.input.length() != 0) {
        Token t = s.scanToken();
        if (t.typeName(t.type) == "END") {
          break;
        }
	if (t.typeName(t.type) != "COMMENT") {
          outlist.push_back(t);
        }
	totalTokens++;
      }
      Token t = s.scanToken();
      outlist.push_back(t);
      return outlist;
    }

int main(int argc, char* argv[]) {
  vector<Token> list = makeTokenList(argv[1]);
  Parser p = Parser(list);
  try {
    p.datalogProgram();
    cout << "Success!" << endl;
    cout << p.d.toString();
  } catch (runtime_error& error) {
      cout << error.what();
  }
  return 0;
}

