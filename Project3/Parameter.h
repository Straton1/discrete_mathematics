#pragma once
#include <string>

using namespace std;

class Parameter {

  private:

  public:

    string value;

    Parameter(const string& value) : value(value) {}

    string toString() const {
      return value;
    }
};
