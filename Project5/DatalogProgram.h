#pragma once
#include "Predicate.h"
#include "Rule.h"
#include <string>
#include <sstream>
#include <set>
using namespace std;

class DatalogProgram {

  private:

  public:

    vector<Predicate> schemesAll;
    vector<Predicate> factsAll;
    vector<Rule> rulesAll;
    vector<Rule> currRules;
    vector<Predicate> queriesAll;
    set<string> domainAll;

    string toString() const {
      stringstream out;
      out << "Schemes(" << schemesAll.size() << "):" << endl;
      for (int i=0; i < (schemesAll.size()); i++) {
	out << "  " << schemesAll[i].toString() << endl;
      }
      out << "Facts(" << factsAll.size() << "):" << endl;
      for (int i=0; i < (factsAll.size()); i++) {
	out << "  " << factsAll[i].toString() << "." << endl;
      }
      out << "Rules(" << rulesAll.size() << "):" << endl;
      for (int i=0; i < (rulesAll.size()); i++) {
	out << "  " << rulesAll[i].toString() << "." << endl;
      }
      out << "Queries(" << queriesAll.size() << "):" << endl;
      for (int i=0; i < (queriesAll.size()); i++) {
	out << "  " << queriesAll[i].toString() << "?" << endl;
      }
      out << "Domain(" << domainAll.size() << "):" << endl;
      for (set<string>::iterator i = domainAll.begin(); i != domainAll.end(); ++i) {
	out << "  " << *i << endl;
      }

      return out.str();
    }

    void clearCurrRules(){
      currRules.clear();
    }
};
