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
      for (int i=0; i < (parameters.size()-1); i++) {
	      out << parameters[i].toString() << ",";
      }
      out << parameters.back().toString() << ")";
      return out.str();
    }
};
