#include "Token.h"      // Token class and TokenType definitions
#include "Scanner.h"    // Scanner class for generating tokens
#include <iostream>     // For input/output (cout)
#include <fstream>      // For file input (ifstream)
#include <sstream>      // For reading entire file into a string
#include <string>       // For std::string

using namespace std;

/*
 * main
 * ----
 * Entry point of the program.
 * Reads an input file specified on the command line, scans it into tokens
 * using the Scanner class, prints each token, and reports the total number
 * of tokens found.
 */
int main(int argc, char* argv[]) {

  // Input file stream
  ifstream in;

  // Open the input file provided as the first command-line argument
  in.open(argv[1]);

  // Stringstream used to read the entire file contents at once
  stringstream ss;
  ss << in.rdbuf();

  // Store the full input file as a single string
  string input = ss.str();

  // Counter for the number of tokens (excluding END until later)
  int totalTokens = 0;

  // Create a Scanner object using the input string
  Scanner s = Scanner(input);

  // Continue scanning tokens while there is still input remaining
  while (s.input.length() != 0) {

    // Scan the next token from the input
    Token t = s.scanToken();

    // Stop processing if the END token is reached
    if (t.typeName(t.type) == "END") {
      break;
    }

    // Print the token in the required format
    cout << t.toString() << endl;

    // Increment the token count
    totalTokens++;
  }

  // Scan and print the final END token
  Token t = s.scanToken();
  cout << t.toString() << endl;

  // Print the total number of tokens, including END
  cout << "Total Tokens = " << (totalTokens + 1) << endl;

  // Return value indicating program completion
  return 1;
}
