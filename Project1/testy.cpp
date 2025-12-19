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
  Token t = s.scanToken();
  cout << t.toString() << endl;
  cout << "Total Tokens = " << (totalTokens + 1) << endl;
  cout << s.input << endl;
  return 1;
}
