#pragma once
#include <vector>
#include "Relation.h"
using namespace std;

class Database {

  private:

  public:

    vector<Relation> relations;

    // vector<Relation> evalRelations;

    void addRelation(const Relation& relation) {
      relations.push_back(relation);
    }

    // void addEvalRelation(const Relation& relation) {
    //   evalRelations.push_back(relation);
    // }

};
