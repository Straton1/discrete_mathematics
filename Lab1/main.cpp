#include <iostream>
#include "Token.h"
#include "Scanner.h"
using namespace std;

int main() {
  string input = "     ,";
  Scanner s = Scanner(input);
  Token t = s.scanToken();
  cout << t.toString() << endl;
}
