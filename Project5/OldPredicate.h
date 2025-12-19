#pragma once
#include <string>
#include <sstream>
#include <vector>
#include "Parameter.h"
using namespace std;

class Predicate {

  private:

  public:

    string name;
    vector<Parameter> parameters;

    string toString() const {
      stringstream out;
      out << name << "(";
      int i = 0;
      for (auto& parameter : parameters) {
        if (i == 0) {
          out << parameters[i].toString();
        }
        else {
          out << "," << parameters[i].toString();
        }
      }
      out << ")";
      return out.str();
    }
};
