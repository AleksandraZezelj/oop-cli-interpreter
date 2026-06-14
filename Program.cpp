#include "Program.h"

Program::Program()
	: it(commands.end())
{}

Program::~Program() {
	// Ako se neke komande nisu obrisale na kraju brisemo sve sto je ostalo
	resetProgram();
}

void Program::add(Command* cmd) {
	commands.push_back(cmd);
	if (commands.size() == 1) it = commands.begin();
}

void Program::setPrinter(Printer* printer) {
	this->printer = printer;
}

void Program::executeNext() {

	(*it)->execute(printer);
	it++;
}

bool Program::hasNext() {
	return it != commands.end();
}

void Program::resetProgram() {
	for (auto c : commands) delete c;
	commands.clear();
	it = commands.end();
}



