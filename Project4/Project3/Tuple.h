#pragma once
#include <vector>
#include <string>
#include <sstream>
#include "Scheme.h"
using namespace std;

class Tuple : public vector<string> {

  public:

    Tuple(vector<string> values) : vector<string>(values) { }

    string toString(const Scheme& scheme) const {
      const Tuple& tuple = *this;
      stringstream out;
      for (int i = 0; scheme.size() > (i + 1); i++) {
	out << scheme.at(i) << "=" << tuple.at(i) << ", ";
      }
      out << scheme.back() << "=" << tuple.back();
      return out.str();
    }

};
