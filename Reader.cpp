#include "Reader.h"

#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
using namespace std;

Reader::Reader(istream* input)
	:input(input)
{}

string Reader::getLine() {
	string line;
	getline(*input, line);

	if (line.length() > 512) {
		line = line.substr(0, 512);
	}

	return line;
}

bool Reader::isEof() {
	if (input->eof()) {
		input->clear();
		return true;
	}
	return false;
}

ConsoleReader::ConsoleReader()
	:Reader(&cin)
{}

FileReader::FileReader(string path)
: Reader(new ifstream(path))
{}

FileReader::~FileReader() {
	delete input;
}

StringReader::StringReader(string argument)
	:Reader(new istringstream(argument))
{}

StringReader::~StringReader() {
	delete input;
}
