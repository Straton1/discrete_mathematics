#include "Token.h"
#include "Scanner.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
using namespace std;

int main(int argc, char* argv[]) {
  ifstream in;
  in.open(argv[1]);
  stringstream ss;
  ss << in.rdbuf();
  string input = ss.str();
  int totalTokens = 0;
  Scanner s = Scanner(input);
  while (s.input.length() != 0) {
    Token t = s.scanToken();
    if (t.typeName(t.type) == "END") {
      break;
    }
    cout << t.toString() << endl;
    totalTokens++;
  }
  Token t = s.scanToken();
  cout << t.toString() << endl;
  cout << "Total Tokens = " << (totalTokens + 1) << endl;
  return 1;
}
