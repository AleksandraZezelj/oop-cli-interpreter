#include "Commands.h"
#include "Executor.h"
#include "Exceptions.h"

#include <iostream>
#include <ctime>
#include <fstream>
#include <cstdio>

using namespace std;

Command::Command()
	:input(nullptr)
{}

Command::~Command() {
	delete input;
}

void Command::setInput(Reader* reader) {
	input = reader;
}

bool Command::needsArgument() {
	return false;
}


Echo::~Echo(){}

Echo::Echo(vector<string>options)
	:options(options)
{}

void Echo::setInput(Reader* reader) {
	this->input = reader;
}

bool Echo::needsArgument() {
	return true;
}

// Echo::execute - ispisuje tekst argumenta
void Echo::execute(Printer* printer){
	string line = "";
	while (true) {
		line += input->getLine();
		if (input->isEof()) break;
		line += "\n";
		
	}

	if (!line.empty() && line.back() == '\n') {
		line.pop_back();
	}

	for (string option : options) {
		if (option == "-r") {
			string newLine = "";
			for (int i = line.size() - 1; i >= 0; i--) {
				newLine += line[i];
			}
			printer->print(newLine);
		}
		else if(option != "-r")
			throw CommandOption(option);
	}
	if (options.empty()) {
		printer->print(line);
	}
	
}

Wc::Wc(vector<string>options)
	:options(options)
{}

Wc::~Wc() {}

void Wc::setInput(Reader* reader) {
	this->input = reader;
}

bool Wc::needsArgument() {
	return true;
}

// Wc::execute - obradjuje opcije -w i -c i salje rezultat Printer-u
void Wc::execute(Printer* printer) {
	string line = "";

	//dodaje novi red ako postoji naredna linija
	bool addBefore = false;
	while (true) {
		
		line += input->getLine();
		
		if (input->isEof()) break;

		line += '\n';
	}

	if (!line.empty() && line.back() == '\n') {
		line.pop_back();
	}

	try{
		for(string option : options){
	
			if (option == "-w") {
				printer->print(countWords(line));
			}
			else if (option == "-c") {
				printer->print(countChars(line));
			}
			else if (option == "-s") {
				printer->print(countSentences(line));
			}
			else {
				// Ako je nepoznata opcija, baca se CommandOption izuzetak
				throw CommandOption(option);
			}

		}
	}
	catch (const CommandOption& e) {
		// Hvatanje izuzetaka opcija i ispis poruke
		printer->printError(e.getMessage());
	}
	
}

// countWords - pomocna funkcija za brojanje reci
int Wc::countWords(string line){
	bool inWord = false;
	int counter = 0;
	for (char c : line) {
		if (!isspace(c)) inWord = true;
		else if (isspace(c) && inWord) {
			counter += 1;
			inWord = false;
		}
	}
	// Ako linija zavrsava sa recju bez razmaka povecavamo counter na kraju.
	if (inWord) counter += 1;

	return counter;
}

// countChars - pomocna funkcija za brojanje karaktera
int Wc::countChars(string line){
	int counter = 0;
	for (char c : line) {
		counter += 1;
	}

	return counter;
}


int Wc::countSentences(string line) {
	int counter = 0;
	for (char c : line) {
		if (c == '.' || c == '!' || c == '?') {
			counter++;
		}
	}

	return counter;
}


Time::Time(vector<string>options)
	:options(options)
{}

string Time::getTime() {
	return TimeNow;
}

// Time::execute  - formatira i salje trenutno vreme
void Time::execute(Printer* printer) {

	// Dobijamo trenutno vreme i formatiramo ga u string za Printer
	std::time_t now = std::time(nullptr);
	std::tm localTime;
	localtime_s(&localTime, &now);

	TimeNow = to_string(localTime.tm_hour) + ":"
		+ to_string(localTime.tm_min) + ":"
		+ to_string(localTime.tm_sec);
	int msecOdPonoci = localTime.tm_sec * 1000 + localTime.tm_min * 60 * 1000 + localTime.tm_hour * 60 * 60 * 1000;
	for (string option : options) {

		if (option == "-s") {
			printer->print(to_string(localTime.tm_sec));
		}
		else if (option == "-m") {
			printer->print(to_string(localTime.tm_min));
		}
		else if (option == "-h") {
			printer->print(to_string(localTime.tm_hour));
		}
		else if (option == "-ms") {
			printer->print(to_string(localTime.tm_sec*1000));
		}
		else if (option == "-night") {
			printer->print(to_string(msecOdPonoci));
		}
		else if (option != "-m" || option != "-h" || option != "-s" || option != "-ms" || option != "-night") {
			// Ako je nepoznata opcija, baca se CommandOption izuzetak
			throw CommandOption(option);
		}

	}
	if (options.empty()) {
		printer->print(getTime());
		}
}

Date::Date(){}

string Date::getDate() {
	return currDate;
}

// Date::execute - formatira i salje trenutan datum
void Date::execute(Printer* printer) {

	// Dobijamo trenutan datum i formatiramo ga u string za Printer
	std::time_t now = std::time(nullptr);
	std::tm localDate;
	localtime_s(&localDate, &now);

	currDate = to_string(localDate.tm_mday) + "/"
		+ to_string(localDate.tm_mon + 1) + "/"
		+ to_string(localDate.tm_year + 1900);

	printer->print(getDate());
}

Touch::Touch(const string& filename) 
	:filename(filename)
{}

// Touch::execute - kreira fajl, baca FileException u slucaju greske
void Touch::execute(Printer* printer) {

	// Proveravamo da li fajl vec postoji pre kreiranja
	ifstream in(filename);

	try{
		if (in.is_open())
			throw FileException(filename);

		// Pokusavamo da kreiramo fajl i bacamo izuzetak ako ne mozemo
		ofstream outfile(filename);
		if (!outfile)
			throw FileException(filename);
	}
	catch (const FileException& e) {
		// Ispis poruke korisniku u slucaju greske
		printer->printError(e.getMessage());
	}
}

Truncate::Truncate(const string& filename)
	:filename(filename)
{}

// Truncate::execute brise sadrzaj fajla sa zadatim imenom
void Truncate::execute(Printer* printer) {
	
	try{
		ofstream file(filename);

		// Pokusavamo da kreiramo fajl i bacamo izuzetak ako ne mozemo
		if (!file) {
			throw FileException(filename);
		}
	}
	catch (const FileException& e) {

		// Ako fajl ne moze da se otvori ispisace se greska.
		printer->printError(e.getMessage());
	}
}

Rm::Rm(const string& filename)
	:filename(filename)
{
}

// Rm::execute brise fajl sa zadatim imenom iz tekuceg direktorijuma
void Rm::execute(Printer* printer) {

	try {

		// Funkcija vraca 0 ako je brisanje uspelo
		if (remove(filename.c_str()) != 0) {
			throw FileException(filename);
		}
	}
	catch (const FileException& e) {
		printer->printError(e.getMessage());
	}
}

Head::Head(int numFromOption)
	:numFromOption(numFromOption)
{}

Head::~Head() {}

void Head::setInput(Reader* reader) {
	this->input = reader;
}

bool Head::needsArgument() {
	return true;
}

// Head::execute - ispisuje prvih nekoliko unetih linija, a ostale ignorise
void Head::execute(Printer* printer) {
	string line = "";
	int num = 0;
	while (true) {
		if (input->isEof()) break;
		if (num < numFromOption) {
			line += input->getLine();
			if (!input->isEof() && num < numFromOption - 1) {
				line += "\n";
			}

			
		}
		else input->getLine();
		num++;
		if (input->isEof()) break;

	}

	if (!line.empty() && line.back() == '\n') {
		line.pop_back();
	}

	printer->print(line);
}

Tr::Tr(string what, string with)
	:what(what)
	,with(with)
{}

Tr::~Tr(){}

void Tr::setInput(Reader* reader) {
	this->input = reader;
}

bool Tr::needsArgument() {
	return true;
}

// Tr::execute - cita sav ulazni tekst i menja sve pojave niza 'what' nizom 'with'
// Ukoliko je 'with' prazan, pojave niza 'what' se uklanjaju iz teksta
void Tr::execute(Printer* printer) {
	string text = "";
	while (true) {
		text += input->getLine();
		if (input->isEof()) break;
		text += "\n";

	}

	// Ako je niz koji trazimo prazan, 
	// nema sta da se menja, samo ispisujemo original
	if (what.empty()) {
		printer->print(text);
		return;
	}

	string result = "";
	for (int i = 0; i < text.length();) {

		// Proveravamo da li podstring koji pocinje na 'i' odgovara onome sto trazimo
		if (i+what.length()<= text.length() && (text.substr(i, what.length())) == what) {
			result += with;
			i += what.length();
		}
		else {
			result += text[i];
			i++;
		}
	}

	printer->print(result);
}

Prompt::Prompt(string argument)
	:argument(argument)
{}

// Prompt::execute - komanda sluzi za promenu simbola komandne linije u Executor-u
void Prompt::execute(Printer* printer) {
	Executor::promptSymbol = argument + " ";

}

Batch::Batch(const string& filename) 
	:filename(filename)
{}

// Batch::execute - otvara dati fajl i prosledjuje svaku liniju novom Executor-u na izvrsavanje
void Batch::execute(Printer* printer) {

	try{
		//Kreiramo citac za fajl
		ifstream file(filename);
		string line;

		
		if (!file.is_open())
			throw FileException(filename);

		while (getline(file, line)) {

			//Prskacemo prazne redove
			if (line.empty()) continue;

			Executor newExecutor;
			newExecutor.setPrinter(printer);
			newExecutor.executeLine(line);
		}
	}
	catch (const FileException& e) {
		printer->printError(e.getMessage());
	}
}



