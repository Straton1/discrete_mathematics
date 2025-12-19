#pragma once
#include <algorithm>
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
      // cout << "index is: " << index << endl;
      for (auto& tuple : tuples) {
        // cout << "in for loop" << endl;
        // for (auto& val : tuple) {
        //   cout << val;
        // }
        // cout << endl;
	      if (value == tuple[index]) {
          // cout << "in if" << endl;
	       result.addTuple(tuple);
	      }
      }
      // cout << "out of for loop" << endl;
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

    // pass in a list of indexes for the order of new columns
    Relation project(vector<int> newColumns) {
      Scheme newScheme({});
      int i = 0;
      // cout << "making new scheme" << endl;
      for (auto& index : newColumns) {
        // cout << "inside for loop: index = " << index << ", i = " << i << endl;
	      newScheme.push_back(scheme[index]);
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
      int i = 0;
      int indicator = 1;
      for (unsigned leftIndex = 0; leftIndex < leftScheme.size(); leftIndex++) {
        // const string& leftName = leftScheme.at(leftIndex);
        // const string& leftValue = leftTuple.at(leftIndex);
        //cout << "left name: " << leftName << " value: " << leftValue << endl;
        for (unsigned rightIndex = 0; rightIndex < rightScheme.size(); rightIndex++) {
          // const string& rightName = rightScheme.at(rightIndex);
          // const string& rightValue = rightTuple.at(rightIndex);
          //cout << "right name: " << rightName << " value: " << rightValue << endl;
          if ((leftScheme.at(leftIndex) == rightScheme.at(rightIndex))) {
            i++;
	          if (leftTuple.at(leftIndex) == rightTuple.at(rightIndex)) {
	            indicator = indicator & 1;
	          }
            else {
              indicator = indicator & 0;
            }
          }
        }
      }

      if (i == 0) {
        return true;
      }
      
      if (indicator == 1) {
        return true;
      }

      return false;
    }

    // Relation join(const Relation& right) {
    //   const Relation& left = *this;
    //   Scheme newScheme = scheme;
    //   for (auto& column : right.scheme) {
	  //     newScheme.push_back(column);
    //   }
    //   Relation result(name, newScheme);
    //   for (auto& leftTuple : left.tuples) {
	  //     cout << "left tuple: " << leftTuple.toString(left.scheme) << endl;
	  //     Tuple newTuple = leftTuple;
	  //       for (auto& rightTuple : right.tuples) {
	  //         cout << "right tuple: " << rightTuple.toString(right.scheme) << endl;
	  //         for (auto& element : rightTuple) {
	  //           newTuple.push_back(element);
	  //         }
	  //       result.addTuple(newTuple);
	  //       newTuple = leftTuple;
	  //     }
    //   }
    //   return result;
    // }

    // static joinSchemes(const Scheme& s1, const Scheme& s2) {
    //   Scheme result = s1;
    //   int i = 0;
    //   for (auto& column1 : s1) {
    //     int j = 0;
    //     for (auto& column2 : s2) {
    //       if (column1 == column2) {
    //         matchingColumns.push_back({i, j});
    //       }
    //       else {
    //         if (column2 != result.end()) {
    //           result.push_back(column2);
    //         }
    //       }
    //       j++;
    //     }
    //     i++;
    //   }
    //   return result;
    // }

    static Tuple joinTuple(const vector<int> matchingColumns, const Tuple& t1, const Tuple& t2) {
      Tuple result = t1;
      int rightIndex = 0;
      for (auto& val : t2) {
        auto it = find(matchingColumns.begin(), matchingColumns.end(), rightIndex);
        if (!(it != matchingColumns.end()) || (matchingColumns.size() == 0)) {
          result.push_back(val);
        }
        rightIndex++;
      }
      // cout << matchingColumns[0] << endl;
      // cout << "output tuple: ";
      // for (auto& val : result) {
        
      //   cout << val << " ";
      // }
      // cout << endl;
      return result;
    }

    Relation join(const Relation& r2, const string& name) {
      const Relation& r1 = *this;
      // join scheme
      Scheme resultScheme = r1.scheme;
      vector<int> matchingColumns = {};
      for (auto& column1 : r1.scheme) {
        int j = 0;
        for (auto& column2 : r2.scheme) {
          if (column1 == column2) {
            matchingColumns.push_back(j);
          }
          j++;
        }
      }
      for (int i = 0; i < r2.scheme.size(); i++) {
        auto it = find(matchingColumns.begin(), matchingColumns.end(), i);
        if (!(it != matchingColumns.end()) || (matchingColumns.size() == 0)) {
          resultScheme.push_back(r2.scheme[i]);
        }
      }
      // for (auto& val : matchingColumns) {
      //   cout << val << endl;
      // }
      // for (auto& val : r2.scheme) {
      //   cout << val << endl;
      // }
      // for (auto& val : resultScheme) {
      //   cout << val << endl;
      // }
      // see if t1 and t2 are joinable
      Relation result(name, resultScheme);
      for (auto& t1 : r1.tuples) {
        // cout << "t1: ";
        // for (auto& val : t1) {
        //   cout << val << " ";
        // }
        // cout << endl;
	      for (auto& t2 : r2.tuples) {
          // cout << "t2: ";
          // for (auto& val : t2) {
          //   cout << val << " ";
          // }
          // cout << endl;
	        if (joinable(r1.scheme, r2.scheme, t1, t2)) {
            Tuple newTuple = joinTuple(matchingColumns, t1, t2);
            result.addTuple(newTuple);
          }
        }
      }
    return result;
    }

};
