#include "node.h"
#include "graph.h"

#include <iostream>

using namespace std;

int main() {
  Graph graph(3);
  graph.addEdge(1,2);
  graph.addEdge(1,0);
  graph.addEdge(0,1);
  graph.addEdge(1,1);
  cout << graph.toString();
}
