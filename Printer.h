#pragma once
#include <string>
#include <ostream>
#include <sstream>


using namespace std;

// Printer: apstraktna klasa za ispis
class Printer {
public:
	Printer(ostream* output);

	virtual ~Printer();

	// print(string) - ispisuje string
	virtual void print(const string& s);

	// print(int) - ispisuje broj
	virtual void print(const int& n);

	void printError(const string& s);

protected:
	ostream* output;
private:
};

// ConsolePrinter: ispisuje na standardni izlaz (cout)
class ConsolePrinter : public Printer {
public:
	ConsolePrinter();

	void print(const string& s) override;

	void print(const int& n) override;

private:
};

class FilePrinter : public Printer {
public:
	FilePrinter(string filename, bool append = false);
	~FilePrinter();
private:
};

class StringPrinter : public Printer {
public:
	StringPrinter(string& buffer);
	~StringPrinter();
private:
	ostringstream oss;
	string& targetBuffer;
};

