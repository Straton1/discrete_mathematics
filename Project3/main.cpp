#include "Interpreter.h"
#include <iostream>
using namespace std;

int main(int argc, const char* argv[]) {

  Interpreter i;

  i.makeDatalogProgram(argv[1]);

  // cout << i.dp.toString();

  i.evalSchemes();

  i.evalFacts();

  i.evalQueries();

  return 0;
}