#include "Interpreter.h"
#include <iostream>
using namespace std;

int main(int argc, const char* argv[]) {

  Interpreter i;

  i.makeDatalogProgram(argv[1]);

  i.evalSchemes();

  i.evalFacts();

  stringstream ss;
  i.evalRules(0, ss);

  i.evalQueries();

  return 0;
}
