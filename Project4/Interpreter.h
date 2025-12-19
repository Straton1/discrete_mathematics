#pragma once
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

  static bool isElementInStream(stringstream& ss, const string& element) {
    string content = ss.str();
    return content.find(element) != string::npos;
  }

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
    cout << "Query Evaluation" << endl;
    // iterate through every query presented
    int x = 0;
    for (auto& query : dp.queriesAll) {
      // cout << "query number " << x << endl;
      x++;
      // for each query, compare every relation to see which has the same name
      // for (auto& relation : database.relations) {
      //   cout << relation.name << ", ";
      // }
      // cout << endl;
      for (auto& relation : database.relations) {
        if (query.name == relation.name) {
          // if (relation.tuples.size() == 0) {
          //   continue;
          // }
          // cout << relation.name << ": size - " << relation.tuples.size() << endl;
          // for (auto& tuple : relation.tuples) {
          //   for (auto& val : tuple) {
          //     cout << "  " << val << " ";
          //   }
          //   cout << endl;
          // }
          // cout << endl;
          // set up a new relation to make changes to and set it equal to the relation we are looking at
          // vector<string> newQueryParameters;
          // for (auto& param : query.parameters) {
          //   newQueryParameters.push_back(param.toString());
          // }
          Scheme newScheme({});
          Relation newRelation = relation;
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
              // cout << "post" << endl;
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
          // cout << "incrimenting i" << endl;
          i++;
          }
          // cout << "exiting parameter for loop" << endl;
          // for (auto& j : newColumns) {
          //   // cout << "newColumns -- " << newColumns[j] << endl;
          // }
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
          //database.addRelation(newRelation);
        }
        // cout << "continuing relation for loop" << endl;
      }
    }
  }

  void evalRules(int passes, stringstream &ss) {
    passes++;
    int tupleCountA = 0;
    for (auto& relation : database.relations) {
      for (auto& tuple : relation.tuples) {
        tupleCountA++;
      }
    }
    // cout << "before step 1" << endl;
    // 1. evaluate the predicates on the right hand side of the rule
      // iterate through every rule presented
      int x = 0;
      for (auto& rule : dp.rulesAll) {
        ss << rule.toString() << "." << endl;
        Database ruleBase;
        // iterate through right hand side of the rule and evaluate
        for (auto& p : rule.plist) {
          // cout << "predicate number " << x << endl;
          x++;
          // for each predicate, compare every relation to see which has the same name
          for (auto& relation : database.relations) {
            if (p.name == relation.name) {
              // set up a new relation to make changes to and set it equal to the relation we are looking at
              // vector<string> newpredParameters;
              // for (auto& param : p.parameters) {
              //   newpredParameters.push_back(param.toString());
              // }
              Scheme newScheme({});
              Relation newRelation(p.name, newScheme);
              newRelation = relation;
              // get ready to iterate through parameters of the predicate
              int i = 0;
              set<string> temp;
              vector<int> newColumns= {};
              for (auto& parameter : p.parameters) {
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
                    while (parameter.toString() != p.parameters[tempi].toString()) {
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
              // for (auto& j : newColumns) {
              //   // cout << "newColumns -- " << newColumns[j] << endl;
              // }
              newRelation = newRelation.project(newColumns);
              // cout << "projected the new columns for the new relation" << endl;
              newRelation = newRelation.rename(newScheme);
              // cout << "renamed the relation accordingly" << endl;
              // if the relation has anthing in it, print out what needs to be
              if (newRelation.tuples.size() != 0) {
                //cout << query.toString() << "? Yes(" << newRelation.tuples.size() << ")" << endl;
                // cout << "before if statement" << endl;
                if (!newRelation.scheme.empty()) {
                  // cout << newRelation.toString();
                }
                // cout << "bottom of the if statement" << endl;
              }
              // likewise for the opposite
              else {
                //cout << p.toString() << "? No" << endl;
              }
              // cout << "necessary info printed" << endl;
              // save the new relation to the database
              ruleBase.addRelation(newRelation);
            }
            // cout << "continuing relation for loop" << endl;
          }
        }
        // cout << "before step 2" << endl;
    // 2. Join the relations of that result
        Relation result = ruleBase.relations[0];
        for (int relationIndex = 1; relationIndex < ruleBase.relations.size(); relationIndex++) {
          result = result.join(ruleBase.relations[relationIndex], rule.hpred.name);
        }
        // cout << result.toString();
        // cout << "before step 3" << endl;
    // BUGGY :(
    // 3. Project the columns that appear in the head predicate
        vector<int> columnsList({});
        //cout << "before for loop one" << endl;
        int iterator = 0;
        while (rule.hpred.name != database.relations[iterator].name) {
          iterator++;
        }
        Relation originalRelation = database.relations[iterator];
        // cout << rule.hpred.name << endl;
        // cout << database.relations[iterator].name << endl;
        // cout << "before for outer loop" << endl;
        for (auto& param : rule.hpred.parameters) {
          //cout << "before inner for loop" << endl;
          int z = 0;
          for (auto& val : result.scheme) {
            //cout << "before if statement" << endl;
            if (param.toString() == val) {
              //cout << "inside if statement" << endl;
              columnsList.push_back(z);
            }
            z++;
          }
        }
        // cout << "out of for loops" << endl;
        // cout << result.toString() << endl;
        // for (auto& num : result.scheme) {
        //   cout << num << " ";
        // }
        // cout << endl;
        // for (auto& num : columnsList) {
        //   cout << num << " ";
        // }
        // cout << endl;
        result = result.project(columnsList);
        // cout << "after project" << endl;
        //cout << result.toString();
        // cout << "before step 4" << endl;
    // 4. Rename the relation to make it union-compatible
        // for (auto& val : result.scheme) {
        //   cout << val << endl;
        // }
        result = result.rename(database.relations[iterator].scheme);
        // cout << "before stringstream update" << endl;
        // //cout << result.toString();
        // if (database.relations.count(result) > 0) {
        //   ss << result.toString();
        // }
        // cout << "before step 5" << endl;
    // 5. Union with the relation in the database
        // int iterator = 0;
        // while (rule.hpred.name != database.relations[iterator].name) {
        //   iterator++;
        // }
        long unsigned int sizeA = database.relations[iterator].tuples.size();
        long unsigned int sizeB = database.relations[iterator].tuples.size();
        Relation stringResult(result.name, result.scheme);
        // cout << "before tuple fpr loop" << endl;
        for (auto& tuple : result.tuples) {
          database.relations[iterator].addTuple(tuple);
          if (sizeA != database.relations[iterator].tuples.size()) {
            sizeA++;
            stringResult.addTuple(tuple);
          }
        }
        // cout << "before if" << endl;
        if (sizeB != database.relations[iterator].tuples.size()) {
          // cout << "inside if" << endl;
          // for (auto& val : result.scheme) {
          //   cout << val << endl;
          // }
          // cout << result.toString();

          // Relation stringResult(result.name, result.scheme);

          // for (auto& tuple : result.tuples) {
          //   auto it = find(originalRelation.tuples.begin(), originalRelation.tuples.end(), tuple);
          //   if (it != originalRelation.tuples.end()) {
          //     stringResult.addTuple(tuple);
          //   }
          // }

          // if (isElementInStream(ss, result.toString())); {
          ss << stringResult.toString();
          // }

          // ss << result.toString();

          // cout << "after to string" << endl;
        }
      }
      // check to see if it needs to be run again
      int tupleCountB = 0;
      // cout << "before relation for loop" << endl;
      for (auto& relation : database.relations) {
        for (auto& tuple : relation.tuples) {
          tupleCountB++;
        }
      }
      // cout << "before recursion" << endl;
      if (tupleCountA != tupleCountB) {
        evalRules(passes, ss);
      }
      // rule evaluation output
      else {
        cout << "Rule Evaluation" << endl;
        cout << ss.str() << endl;
        cout << "Schemes populated after " << passes << " passes through the Rules." << endl << endl;

      }
  }


};


