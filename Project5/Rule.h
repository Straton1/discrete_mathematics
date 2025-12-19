#pragma once
#include <vector>
#include <sstream>
#include <string>
#include "Predicate.h"

using namespace std;

class Rule {

  private:

  public:

    Predicate hpred;
    vector<Predicate> plist;

    string toString() const {
      stringstream out;
      out << hpred.toString() << " :- ";
      for (int i = 0; i < (plist.size()-1); i++) {
	out << plist[i].toString() << ",";
      }
      out << plist.back().toString();
      return out.str();
    }
};
