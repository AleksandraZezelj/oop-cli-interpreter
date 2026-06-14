#pragma once
#include <string>
#include <vector>

// ParsedCommand: struktura koja cuva ime komande, opcije i argument
class ParsedCommand {
public:
	ParsedCommand();
	std::string CommandName;
	std::vector<std::string> options;
	std::string argument;


	std::string outputFileName;
	std::string inputFileName;
	bool appendMode;

	bool hasArgument;

	// argumentIsQuoted: da li je argument bio u navodnicima
	bool argumentIsQuoted;


	// Polje za opciju koja sadrzi broj
	int numFromOption;

	std::string replacementString;
	std::string trWhatString;
};
