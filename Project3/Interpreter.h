#pragma once
#include "DatalogProgram.h"
#include "Scanner.h"
#include "Parser.h"
#include "Database.h"
#include <fstream>
#include <sstream>
#include <string>
using namespace std;

class Interpreter {

public:

  DatalogProgram dp;

  Database database;

  void makeDatalogProgram(string infile) {
    vector<Token> list;
      ifstream in;
      in.open(infile);
      stringstream ss;
      ss << in.rdbuf();
      string input = ss.str();
      Scanner s = Scanner(input);
      int totalTokens = 0;
      while (s.input.length() != 0) {
        Token t = s.scanToken();
        if (t.typeName(t.type) == "END") {
          break;
        }
        if (t.typeName(t.type) != "COMMENT") {
          list.push_back(t);
        }
        totalTokens++;
      }
      Token t = s.scanToken();
      list.push_back(t);
    Parser p = Parser(list);
    try {
      p.datalogProgram();
      //cout << "Success!" << endl;
      //cout << p.d.toString();
    } catch (runtime_error& error) {
        cout << error.what();
    }
    dp = p.d;
    return;
  }

  void evalSchemes() {
    for (auto& scheme : dp.schemesAll) {
      vector<string> newSchemeParameters;
      for (auto& param : scheme.parameters) {
        newSchemeParameters.push_back(param.toString());
      }
      Relation relation(scheme.name, newSchemeParameters);
      database.addRelation(relation);
    }
  }

  void evalFacts() {
    // look at all the facts that the parser found
    for (auto& fact : dp.factsAll) {
      // find the relation that shares the same name as the current fact
      for (auto& relation : database.relations) {
        if (fact.name == relation.name) {
          // change the fact parameters into strings
          vector<string> newFactParameters;
          for (auto& param : fact.parameters) {
            newFactParameters.push_back(param.toString());
          }
          // add the new tuple
          Tuple tuple(newFactParameters);
          relation.addTuple(tuple);
        }
      }
    }
  }

  void evalQueries() {
    // iterate through every query presented
    int x = 0;
    for (auto& query : dp.queriesAll) {
      // cout << "query number " << x << endl;
      x++;
      // for each query, compare every relation to see which has the same name
      for (auto& relation : database.relations) {
        if (query.name == relation.name) {
          // set up a new relation to make changes to and set it equal to the relation we are looking at
          // vector<string> newQueryParameters;
          // for (auto& param : query.parameters) {
          //   newQueryParameters.push_back(param.toString());
          // }
          Scheme newScheme({});
          Relation newRelation(query.name, newScheme);
          newRelation = relation;
          // get ready to iterate through parameters of the query
          int i = 0;
          set<string> temp;
          vector<int> newColumns= {};
          for (auto& parameter : query.parameters) {
            // cout << "query.parameter " << parameter.toString() << endl;
            // parameter is a constant
            if (parameter.toString()[0] == '\'') {
              // cout << "parameter " << i << " is a constant" << endl;
              newRelation = newRelation.selectValue(i, parameter.toString());
            }
            // parameter is a variable
            else {
              // cout << "parameter " << i << " is a variable" << endl;
              // variable is already in relation
              if (temp.count(parameter.toString()) > 0) {
                int tempi = 0;
                while (parameter.toString() != query.parameters[tempi].toString()) {
                  tempi++;
                }
                // cout << "variable " << parameter.toString() << " is already in the relation" << endl;
                // cout << " i = " << i << ", tempi = " << tempi << endl;
                newRelation = newRelation.selectMatch(tempi, i);
              }
              // variable isn't in the relation yet
              else {
                // cout << "variable " << i << " isn't in the relation yet" << endl;
                newColumns.push_back(i);
                newScheme.push_back(parameter.toString());
              }
              // save the variable in case it comes up again later in the query
              temp.insert(parameter.toString());
            }
          //  cout << "incrimenting i" << endl;
            i++;
          }
          // cout << "exiting parameter for loop" << endl;
          for (auto& j : newColumns) {
            // cout << "newColumns -- " << newColumns[j] << endl;
          }
          newRelation = newRelation.project(newColumns);
          // cout << "projected the new columns for the new relation" << endl;
          newRelation = newRelation.rename(newScheme);
          // cout << "renamed the relation accordingly" << endl;
          // if the relation has anthing in it, print out what needs to be
          if (newRelation.tuples.size() != 0) {
            cout << query.toString() << "? Yes(" << newRelation.tuples.size() << ")" << endl;
            // cout << "before if statement" << endl;
            if (!newRelation.scheme.empty()) {
              cout << newRelation.toString();
            }
            // cout << "bottom of the if statement" << endl;
          }
          // likewise for the opposite
          else {
            cout << query.toString() << "? No" << endl;
          }
          // cout << "necessary info printed" << endl;
          // save the new relation to the database
          database.addEvalRelation(newRelation);
        }
        // cout << "continuing relation for loop" << endl;
      }
    }
  }

};


