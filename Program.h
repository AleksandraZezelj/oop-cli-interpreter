#pragma once
#include <list>

#include "Commands.h"
#include "Printer.h"


// Program: cuva listu komandi i omogucava njihovo izvrsavanje
class Program {
public:
	Program();
	~Program();

	// add: dodaje komandu
	void add(Command* cmd);

	// executeNext: izvrsava sledecu komandu
	void executeNext();

	// hasNext: proverava da li ima jos komandi
	bool hasNext();

	// resetProgram: resetuje iterator na pocetak
	void resetProgram();

	void setPrinter(Printer* printer);

private:
	list<Command* > commands;
	list<Command* >::iterator it;
	Printer* printer;
};

