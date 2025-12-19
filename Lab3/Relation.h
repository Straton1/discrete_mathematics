#pragma once
#include <string>
#include <sstream>
#include <set>
#include "Tuple.h"
#include "Scheme.h"
using namespace std;

class Relation {

  private:

    string name;
    Scheme scheme;
    set<Tuple> tuples;

  public:

    Relation(const string& name, const Scheme& scheme) : name(name), scheme(scheme) { }

    void addTuple(const Tuple& tuple) {
      tuples.insert(tuple);
    }

    string toString() const {
      stringstream out;
      for (auto& tuple : tuples) {
	out << tuple.toString(scheme) << endl;
      }
      return out.str();
    }

    Relation select(int index, const string& value) const {
      Relation result(name, scheme);
      // add code here
      for (auto& tuple : tuples) {
	if (value == tuple.at(index)) {
	  result.addTuple(tuple);
	}
      }
      return result;
    }

};
