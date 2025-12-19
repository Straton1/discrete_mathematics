#pragma once
#include <set>
#include <string>
#include <sstream>

using namespace std;

class Node {

  private:

  public:

    set<int> adjacentNodeIDs;
    bool visited = 0;
    int postNum;

    void addEdge(int adjacentNodeID) {
      adjacentNodeIDs.insert(adjacentNodeID);
    }

    string toString() {
      stringstream ss;
      int i = 0;
      for (int nodeID : adjacentNodeIDs) {
	if (i == 0) {
	  ss << "R" << nodeID;
	}
	else {
	  ss << ",R" << nodeID;
	}
	i++;
      }
      return ss.str();
    }
  

};
