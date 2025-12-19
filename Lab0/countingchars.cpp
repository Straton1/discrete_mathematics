#include <iostream>
#include <fstream>
#include <sstream>
#include <cctype>
using namespace std;

int main(int argc, char* argv[]) {
  int chars = 0;
  int lines = 0;
  int wspace = 0;
  int digits = 0;
  int letters = 0;
  ifstream in;
  in.open(argv[1]);
  stringstream ss;
  ss << in.rdbuf();
  string file = ss.str();
  string str;
  char c;
  while (ss.get(c)) { // for (char c : str) {
    chars ++;
    if (c == '\n') {
      lines ++;
    }
    if (isspace(c)) {
      wspace ++;
    }
    if (isdigit(c)) {
      digits ++;
    }
    if (isalpha(c)) {
      letters ++;
    }
  }
  cout << "chars: " << chars << endl;
  cout << "lines: " << lines << endl;
  cout << "wspace: " << wspace << endl;
  cout << "digits: " << digits << endl;
  cout << "letters: " << letters << endl;
}
