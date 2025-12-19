#pragma once
#include <vector>
#include <string>
#include <sstream>
#include <set>
#include "Tuple.h"
#include "Scheme.h"
using namespace std;

class Relation {

  private:

  public:

    string name;
    Scheme scheme;
    set<Tuple> tuples;

    Relation(const string& name, const Scheme& scheme) : name(name), scheme(scheme) { }

    void addTuple(const Tuple& tuple) {
      tuples.insert(tuple);
    }

    string toString() const {
      stringstream out;
      for (auto& tuple : tuples) {
	      out << "  " << tuple.toString(scheme) << endl;
      }
      return out.str();
    }

    Relation selectValue(int index, const string& value) const {
      Relation result(name, scheme);
      for (auto& tuple : tuples) {
	      if (value == tuple.at(index)) {
	       result.addTuple(tuple);
	      }
      }
      return result;
    }

    Relation selectMatch(int indexA, int indexB) const {
      Relation result(name, scheme);
      for (auto& tuple : tuples) {
	      if (tuple.at(indexA) == tuple.at(indexB)) {
	        result.addTuple(tuple);
	      }
      }
      return result;
    }

    Relation project(vector<int> newColumns) {
      Scheme newScheme({});
      int i = 0;
      // cout << "making new scheme" << endl;
      for (auto& index : newColumns) {
        newScheme.push_back("");
        // cout << "inside for loop: index = " << index << ", i = " << i << endl;
	      newScheme[i] = scheme[index];
	      i++;
      }
      // cout << "filling new scheme w tuples" << endl;
      Relation result(name, newScheme);
      for (auto& tuple : tuples) {
        Tuple newTuple({});
        for (auto& index : newColumns) {
          newTuple.push_back(tuple[index]);
        }
	      result.addTuple(newTuple);
      }
      return result;
    }

    Relation rename(Scheme newScheme) {
      Relation result(name, newScheme);
      for (auto& tuple : tuples) {
	      result.addTuple(tuple);
      }
      return result;
    }

};
