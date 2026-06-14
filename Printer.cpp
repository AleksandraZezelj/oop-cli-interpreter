#include "Printer.h"
#include "Exceptions.h"

#include <iostream>
#include <fstream>


Printer::Printer(ostream* output)
	:output(output)
{}

Printer::~Printer(){}

void Printer::print(const string& s) {
	if (output) {
		*output << s;
	}
}

void Printer::print(const int& n) {
	if (output) {
		*output << n;
	}
}


void Printer::printError(const string& s) {
	cerr << s;
}

ConsolePrinter::ConsolePrinter()
	:Printer(&cout)
{}
void ConsolePrinter::print(const string& s) {
	if (output) {
		*output << s;
		*output << endl;
	}
}

void ConsolePrinter::print(const int& n) {
	if (output) {
		*output << n;
		*output << endl;
	}
}

FilePrinter::FilePrinter(string filename, bool append)
	:Printer(nullptr)
{
	ofstream* file;

	if (append) {
		file = new ofstream(filename, ofstream::app);
	}
	else {
		file = new ofstream(filename);
	}

	if (!file->is_open()) {
		delete file;
		throw FileException(filename);
	}

	output = file;

}

FilePrinter::~FilePrinter() {
	delete output;
}

StringPrinter::StringPrinter(string& buffer)
	:Printer(nullptr), targetBuffer(buffer)
{
	// Inicijalizujemo bazni output sa nasim ostringstream outputom
	output = &oss;
}

StringPrinter::~StringPrinter() {

	// Kada printer zavrsi zelimo da nam sacuva rezultat a ne da ga obrise;
	targetBuffer = oss.str();
	// Radi sigurnosti da bazni destruktor ne pokusa obrisati oss
	output = nullptr;
}



