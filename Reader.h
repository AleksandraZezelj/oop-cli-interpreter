#pragma once
#include <string>
#include <istream> 

using namespace std;

// Reader: apstraktna klasa koja cita linije iz izvora podataka (console, file, string)
class Reader {
public:
	Reader(istream* input);
	virtual ~Reader() {};

	string getLine();
	bool isEof();

protected:
	istream* input;
};

// ConsoleReader: cita sa standardnog ulaza
class ConsoleReader : public Reader {
public:
	ConsoleReader();
};

// FileReader: cita iz fajla
class FileReader : public Reader {
public:
	FileReader(string path);
	~FileReader();
};

// StringReader: cita iz string argumenta
class StringReader : public Reader {
public:
	StringReader(string argument);
	~StringReader();
};
