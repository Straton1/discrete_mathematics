#pragma once
#include <map>
#include <unordered_set>
#include <stack>
#include <string>
#include <sstream>
#include "node.h"

using namespace std;

class Graph {

  private:

  public:

    map<int,Node> nodes;
    stack<int> postOrderList;

    Graph(int size) {
      for (int nodeID = 0; nodeID < size; nodeID++) {
        nodes[nodeID] = Node();
      }
    }

    void addEdge(int fromNodeID, int toNodeID) {
      nodes[fromNodeID].addEdge(toNodeID);
    }

    string toString() {
      stringstream ss;
      for (auto& pair: nodes) {
        int nodeID = pair.first;
        Node node = pair.second;
	      ss << "R" << nodeID << ":" << node.toString() << endl;
      }
      return ss.str();
    }

    static Graph makeGraph(const vector<Rule>& rules) {
      Graph graph(rules.size());
      int i = 0;
      int j = 0;
      // add code to add edges to the graph for the rule dependencies
      // for the actual proj maybe change rules to dp.rulesAll
      for (auto& ruleOut : rules) {
        // cout << "from rule R" << i << ": " << ruleOut.toString() << endl;
        for (auto& pred : ruleOut.plist) {
          // cout << "from body predicate: " << pred.toString() << endl;
          j = 0;
          for (auto& ruleIn : rules) {
            // cout << "to rule R" << j << ": " << ruleIn.toString() << endl;
            if (pred.name == ruleIn.hpred.name) {
              graph.addEdge(i, j);
              // cout << "dependency found: (R" << i << ",R" << j << ")" << endl;
            }
          j++;
          }
        }
        i++;
      }
      return graph;
    }
  
    static Graph makeReverseDependencyGraph(const vector<Rule>& rules) {
      Graph graph(rules.size());
      int i = 0;
      int j = 0;
      // add code to add edges to the graph for the rule dependencies
      // for the actual proj maybe change rules to dp.rulesAll
      for (auto& ruleOut : rules) {
        //cout << "from rule R" << i << ": " << ruleOut.toString() << endl;
        for (auto& pred : ruleOut.plist) {
          //cout << "from body predicate: " << pred.toString() << endl;
          j = 0;
          for (auto& ruleIn : rules) {
            //cout << "to rule R" << j << ": " << ruleIn.toString() << endl;
            if (pred.name == ruleIn.hpred.name) {
              graph.addEdge(j, i);
              //cout << "dependency found: (R" << i << ",R" << j << ")" << endl;
            }
          j++;
          }
        }
        i++;
      }
      return graph;
    }

    void clearFLGS() {
    // reset visited flags
      for (auto& pair : nodes) {
        pair.second.visited = 0;
      }
    }

    void dfs(int ruleNum, Node &node) {
      node.visited = 1;
                                                    // cout << ruleNum << endl;
                                                    // cout << "before for loop" << endl;
      for (int index : node.adjacentNodeIDs) {
                                                    // cout << "in for loop" << endl;
        if (!nodes[index].visited && index) {
                                                    // cout << "in if statement" << endl;
          dfs(index, nodes[index]);
        }
      }
      postOrderList.push(ruleNum);
    // cout << ruleNum << endl;
    }

    void dfsForest() {
      // run dfs forest
      for (auto& pair : nodes) {
    // cout << pair.first << endl << endl;
        if (!pair.second.visited) {
          dfs(pair.first, pair.second);
        }
      }
    }

};
