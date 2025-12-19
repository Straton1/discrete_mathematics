#include <iostream>
#include <sstream>
#include <fstream>
using namespace std;
int main(int argc, char* argv[]) {
  ifstream in;
  in.open(argv[1]);
  stringstream ss;
  ss << in.rdbuf();
  string input = ss.str();
  in.close();
  cout << "*** Start of Input ***" << endl;
  cout << input << endl;
  cout << "*** End of Input **" << endl;
}
