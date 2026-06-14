#pragma once
#include "ParsedCommand.h"

using namespace std;

// Parser: parsira liniju teksta u ParsedCommand strukturu.
class Parser {
public:
	Parser();
	ParsedCommand parseCommand(string line);

	vector<ParsedCommand>parsePipeline(string line);
	vector<string>splitByPipe(string line);

private:
	vector<string> tokenize(string line);

	void handleRedirection(string& line, ParsedCommand& parsedCommand);
	string extractFileName(const string& s, int startPos, int& currPos);
	string trim(string s);

	void handleHead(const string& token, ParsedCommand& result);
	void handleTrArgument(const string& token, ParsedCommand& result, int& argCounter);

	string stripQuotes(string s);

};





