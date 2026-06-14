#pragma once
#include <string>
#include <vector>

#include "Printer.h"
#include "Reader.h"


using namespace std;


// Command: apstraktna klasa koja predstavlja naredbu koju program moze izvrsiti.
// Svaka naredba mora implementirati execute metodu.
class Command {
public:
	Command();

	// execute metode: izvrsava komandu i salje rezultat Printer-u
	virtual void execute(Printer* printer) = 0;
	virtual ~Command();

	virtual void setInput(Reader* reader);
	virtual bool needsArgument();

protected:
	Reader* input;
};

// Echo: komanda koja ispisuje tekst sa inputa.
class Echo : public Command {
public:
	Echo(vector<string>options);
	~Echo();
	virtual void execute(Printer* printer) override;
	virtual void setInput(Reader* reader) override;

	virtual bool needsArgument() override;

private:
	vector<string>options;
};

// Wc: komanda koja broji reci i/ili karaktere u tekstu.
class Wc : public Command {
public:
	Wc(vector<string>options);
	~Wc();

	virtual void execute(Printer* printer) override;
	virtual void setInput(Reader* reader) override;

	virtual bool needsArgument() override;
private:
	vector<string>options;

	int countWords(string line);
	int countChars(string line);
	int countSentences(string line);
};

// Time: komanda koja prikazuje trenutno vreme.
class Time : public Command {
public:
	Time(vector<string>options);
	virtual void execute(Printer* printer) override;

	string getTime();
private:
	string TimeNow;
	vector<string>options;
};

// Date: komanda koja prikazuje trenutni datum.
class Date : public Command {
public:
	Date();
	virtual void execute(Printer* printer) override;

	string getDate();
private:
	string currDate;
};

// Touch: komanda koja kreira fajl sa zadatim imenom.
class Touch : public Command {
public:
	Touch(const string& filename);
	virtual void execute(Printer* printer) override;

private:
	string filename;
};



class Truncate : public Command {
public:
	Truncate(const string& filename);
	virtual void execute(Printer* printer) override;

private:
	const string filename;

};

class Rm : public Command {
public:
	Rm(const string& filename);
	virtual void execute(Printer* printer) override;

private:
	string filename;

};

class Head : public Command {
public:
	Head(int numFromOption);
	~Head();
	virtual void execute(Printer* printer) override;
	virtual void setInput(Reader* reader) override;

	virtual bool needsArgument() override;

private:
	int numFromOption;
};

class Tr : public Command {
public:
	Tr(string what, string with);
	~Tr();
	virtual void execute(Printer* printer) override;
	virtual void setInput(Reader* reader) override;

	virtual bool needsArgument() override;

private:
	string what;
	string with;
};

class Prompt : public Command {
public:
	Prompt(string argument);
	virtual void execute(Printer* printer) override;

private:
	string argument;
};

class Batch : public Command {
public:
	Batch(const string& filename);
	virtual void execute(Printer* printer) override;

private:
	string filename;
};



