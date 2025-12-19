#pragma once
#include <stdexcept>
#include <vector>
#include <set>
#include <iostream>
#include "Token.h"
#include "DatalogProgram.h"

using namespace std;

class Parser {

  private:

    vector<Token> tokens;

  public:

    DatalogProgram d;

    Parser(const vector<Token>& tokens) : tokens(tokens) { }

    TokenType tokenType() const {
      return tokens.at(0).type;
    }

    void advanceToken() {
      tokens.erase(tokens.begin());
    }

    void throwError() {
      stringstream out;
      out << "Failure!" << endl;
      out << "  " << tokens.at(0).toString() << endl;
      throw runtime_error(out.str());
    }

    void match(TokenType t) {
      //cout << "match: " << t << endl; // comment this line out later
      if (t == tokenType()) {
	advanceToken();
      }
      else {
	throwError();
      }
    }

    void parameter(Predicate &p) {
      Parameter k(tokens.at(0).value);
      if (tokenType() == STRING) {
	match(STRING);
      }
      else if (tokenType() == ID) {
	match(ID);
      }
      p.parameters.push_back(k);
    }

    void headPredicate(Rule &r) {
      if (tokenType() == ID) {
	r.hpred.name = tokens.at(0).value;
	match(ID);
	match(LEFT_PAREN);
	Parameter l(tokens.at(0).value);
	r.hpred.parameters.push_back(l);
	match(ID);
	idList(r.hpred);
	match(RIGHT_PAREN);
      }
    }

    void predicate(Predicate &p) {
      if (tokenType() == ID) {
	p.name = tokens.at(0).value;
	match(ID);
	match(LEFT_PAREN);
	parameter(p);
	parameterList(p);
	match(RIGHT_PAREN);
      }
    }

    void predicateList(Rule &r) {
      if (tokenType() == COMMA) {
	match(COMMA);
	Predicate p;
	predicate(p);
	r.plist.push_back(p);
	predicateList(r);
      }
    }

    void parameterList(Predicate &p) {
      if (tokenType() == COMMA) {
	match(COMMA);
	parameter(p);
	parameterList(p);
      }
    }

    void stringList(Predicate &f) {
      if (tokenType() == COMMA) {
	match(COMMA);
	Parameter j(tokens.at(0).value);
	f.parameters.push_back(j);
	d.domainAll.insert(tokens.at(0).value);
	match(STRING);
	stringList(f);
      }
    }

    void idList(Predicate &s) {
      if (tokenType() == COMMA) {
	match(COMMA);
	Parameter i(tokens.at(0).value);
	s.parameters.push_back(i);
	match(ID);
	idList(s);
      }
      else {
	// lambda
      }
    }

    void scheme() {
      if (tokenType() == ID) {
	Predicate s;
	s.name = tokens.at(0).value;
	match(ID);
	match(LEFT_PAREN);
	Parameter i(tokens.at(0).value);
	s.parameters.push_back(i);
	match(ID);
	idList(s);
	match(RIGHT_PAREN);
	d.schemesAll.push_back(s);
      }
      else {
	throwError();
      }
    }

    void fact() {
      if (tokenType() == ID) {
	Predicate f;
	f.name = tokens.at(0).value;
	match(ID);
	match(LEFT_PAREN);
	Parameter j(tokens.at(0).value);
	f.parameters.push_back(j);
	d.domainAll.insert(tokens.at(0).value);
	match(STRING);
	stringList(f);
	match(RIGHT_PAREN);
	match(PERIOD);
	d.factsAll.push_back(f);
      }
      else {
	throwError();
      }
    }

    void rule() {
      if (tokenType() == ID) {
	Rule r;
	headPredicate(r);
	match(COLON_DASH);
	Predicate p;
	predicate(p);
	r.plist.push_back(p);
	predicateList(r);
	match(PERIOD);
	d.rulesAll.push_back(r);
      }
      else {
	throwError();
      }
    }

    void query() {
      if (tokenType() == ID) {
	Predicate q;
	predicate(q);
	match(Q_MARK);
	d.queriesAll.push_back(q);
      }
      else {
	throwError();
      }
    }

    void schemeList() {
      if (tokenType() == ID) {
	scheme();
	schemeList();
      }
    }

    void factList() {
      if (tokenType() == ID) {
	fact();
	factList();
      }
    }

    void ruleList() {
      if (tokenType() == ID) {
	rule();
	ruleList();
      }
    }

    void queryList() {
      if (tokenType() == ID) {
	query();
	queryList();
      }
    }

    void datalogProgram() {
      if (tokenType() == SCHEMES) {
	match(SCHEMES);
	match(COLON);
	scheme();
	schemeList();
      }
      else {
	throwError();
      }
      if (tokenType() == FACTS) {
	match(FACTS);
	match(COLON);
	factList();
      }
      else {
	throwError();
      }
      if (tokenType() == RULES) {
	match(RULES);
	match(COLON);
	ruleList();
      }
      else {
	throwError();
      }
      if (tokenType() == QUERIES) {
	match(QUERIES);
	match(COLON);
	query();
	queryList();
      }
      else {
	throwError();
      }
      match(END);
    }
};
