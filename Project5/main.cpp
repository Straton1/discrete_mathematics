#include "Interpreter.h"
using namespace std;

int main(int argc, const char* argv[]) {

  Interpreter i;

  i.makeDatalogProgram(argv[1]);

  i.evalSchemes();

  i.evalFacts();

  i.evalRules();

  i.evalQueries();

  return 0;
}
