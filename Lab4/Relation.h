#pragma once
#include <iostream>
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

    static bool joinable(const Scheme& leftScheme, const Scheme& rightScheme, const Tuple& leftTuple, const Tuple& rightTuple) {
      for (unsigned leftIndex = 0; leftIndex < leftScheme.size(); leftIndex++) {
        const string& leftName = leftScheme.at(leftIndex);
        const string& leftValue = leftTuple.at(leftIndex);
        cout << "left name: " << leftName << " value: " << leftValue << endl;
        for (unsigned rightIndex = 0; rightIndex < rightScheme.size(); rightIndex++) {
          const string& rightName = rightScheme.at(rightIndex);
          const string& rightValue = rightTuple.at(rightIndex);
          cout << "right name: " << rightName << " value: " << rightValue << endl;
	  if ((leftScheme.at(leftIndex) == rightScheme.at(rightIndex)) && (leftTuple.at(leftIndex) == rightTuple.at(rightIndex))) {
	    return true;
	  }
        }
      }
      return false;
    }

    Relation join(const Relation& right) {
      const Relation& left = *this;
      Scheme newScheme = scheme;
      for (auto& column : right.scheme) {
	newScheme.push_back(column);
      }
      Relation result(name, newScheme);
      for (auto& leftTuple : left.tuples) {
	cout << "left tuple: " << leftTuple.toString(left.scheme) << endl;
	Tuple newTuple = leftTuple;
	for (auto& rightTuple : right.tuples) {
	  cout << "right tuple: " << rightTuple.toString(right.scheme) << endl;
	  for (auto& element : rightTuple) {
	     newTuple.push_back(element);
	  }
	  result.addTuple(newTuple);
	  newTuple = leftTuple;
	}
      }
      return result;
    }

};
