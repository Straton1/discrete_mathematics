#pragma once
#include "Scanner.h"
#include "Parser.h"
#include "Database.h"
#include "graph.h"
#include <fstream>
#include <sstream>
#include <string>
#include <iostream>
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

  void evalRules() {
    Graph dependencyGraph(dp.rulesAll.size());
    dependencyGraph = dependencyGraph.makeGraph(dp.rulesAll);
    cout << "Dependency Graph" << endl;
    cout << dependencyGraph.toString() << endl;
    Graph reverseDependencyGraph(dp.rulesAll.size());
    reverseDependencyGraph = reverseDependencyGraph.makeReverseDependencyGraph(dp.rulesAll);
  // cout << "before reverse dfs forest" << endl;
    reverseDependencyGraph.dfsForest();
  // cout << "after rvrs dfs forest" << endl;
    dependencyGraph.clearFLGS();
    reverseDependencyGraph.clearFLGS();
    int ruleNum;
    cout << "Rule Evaluation" << endl;
  // cout << "RDGraph PO list: ";
    while (!reverseDependencyGraph.postOrderList.empty()) {
  // cout << reverseDependencyGraph.postOrderList.top() << endl;
      if (reverseDependencyGraph.nodes[reverseDependencyGraph.postOrderList.top()].visited) {
  // cout << reverseDependencyGraph.postOrderList.top() << ", ";
        reverseDependencyGraph.postOrderList.pop();
      }
      else {
      ruleNum = reverseDependencyGraph.postOrderList.top();
      reverseDependencyGraph.postOrderList.pop();
      cout << "SCC: ";
  // cout << "current node: " << dependencyGraph.nodes[ruleNum].toString() << endl;
      dependencyGraph.dfs(ruleNum, dependencyGraph.nodes[ruleNum]);
      dp.clearCurrRules();
      bool first = 1;
      bool cycle = 0;
      stringstream rs;
      set<int> ruleset;
      while(!dependencyGraph.postOrderList.empty()) {
        ruleset.insert(dependencyGraph.postOrderList.top());
        dependencyGraph.postOrderList.pop();
      }
        for (int current : ruleset) {
          dp.currRules.push_back(dp.rulesAll[current]);
          if (first) {
            first = 0;
            rs << "R" << current;
          }
          else {
            cycle = 1;
            rs << ",R" << current;
          }
          reverseDependencyGraph.nodes[current].visited = 1;
        }
      
    rs << endl;

    cout << rs.str();

    if (dependencyGraph.nodes[ruleNum].adjacentNodeIDs.size() != 0) {
      for (int nodeID : dependencyGraph.nodes[ruleNum].adjacentNodeIDs) {
        if (nodeID == ruleNum) {
          cycle = 1;
        }
      }
    }

// cout << cycle << endl;
      
    stringstream ss;
    int passes = 0;
    bool FLAG = 1;

    while (FLAG) {

      stringstream cs;

      if (dp.currRules.size() == 1 && !cycle) {
        FLAG = 0;
      }

    int tupleCountA = 0;
    for (auto& relation : database.relations) {
      for (auto& tuple : relation.tuples) {
        tupleCountA++;
      }
    }
      int x = 0;
      for (auto& rule : dp.currRules) {
        cs << rule.toString() << "." << endl;
        Database ruleBase;
        for (auto& p : rule.plist) {
          x++;
          for (auto& relation : database.relations) {
            if (p.name == relation.name) {
              Scheme newScheme({});
              Relation newRelation(p.name, newScheme);
              newRelation = relation;
              int i = 0;
              set<string> temp;
              vector<int> newColumns= {};
              for (auto& parameter : p.parameters) {
                if (parameter.toString()[0] == '\'') {
                  newRelation = newRelation.selectValue(i, parameter.toString());
                }
                else {
                  if (temp.count(parameter.toString()) > 0) {
                    int tempi = 0;
                    while (parameter.toString() != p.parameters[tempi].toString()) {
                      tempi++;
                    }
                    newRelation = newRelation.selectMatch(tempi, i);
                  }
                  else {
                    newColumns.push_back(i);
                    newScheme.push_back(parameter.toString());
                  }
                  temp.insert(parameter.toString());
                }
                i++;
              }
              newRelation = newRelation.project(newColumns);
              newRelation = newRelation.rename(newScheme);
              ruleBase.addRelation(newRelation);
            }
          }
        }
        Relation result = ruleBase.relations[0];
        for (int relationIndex = 1; relationIndex < ruleBase.relations.size(); relationIndex++) {
          result = result.join(ruleBase.relations[relationIndex], rule.hpred.name);
        }
        vector<int> columnsList({});
        int iterator = 0;
        while (rule.hpred.name != database.relations[iterator].name) {
          iterator++;
        }
        Relation originalRelation = database.relations[iterator];
        for (auto& param : rule.hpred.parameters) {
          int z = 0;
          for (auto& val : result.scheme) {
            if (param.toString() == val) {
              columnsList.push_back(z);
            }
            z++;
          }
        }
        result = result.project(columnsList);
        result = result.rename(database.relations[iterator].scheme);
        long unsigned int sizeA = database.relations[iterator].tuples.size();
        long unsigned int sizeB = database.relations[iterator].tuples.size();
        Relation stringResult(result.name, result.scheme);
        for (auto& tuple : result.tuples) {
          database.relations[iterator].addTuple(tuple);
          if (sizeA != database.relations[iterator].tuples.size()) {
            sizeA++;
            stringResult.addTuple(tuple);
          }
        }
        cs << stringResult.toString();
      }
      int tupleCountB = 0;
      for (auto& relation : database.relations) {
        for (auto& tuple : relation.tuples) {
          tupleCountB++;
        }
      }
      if (!cycle) {
        if (!FLAG) {
          passes++;
          ss << cs.str();
          cout << ss.str() << passes << " passes: " << rs.str();
        }
        else if (tupleCountA == tupleCountB) {
          FLAG = 0;
          cout << ss.str() << passes << " passes: " << rs.str();
        }
        else {
          ss << cs.str();
          passes++;
        }
      }
      else {
        ss << cs.str();
        passes++;
        if (tupleCountA == tupleCountB) {
          FLAG = 0;
          cout << ss.str() << passes << " passes: " << rs.str();
        }
      }
    }
    }
    }
    cout << endl;
  }



};


