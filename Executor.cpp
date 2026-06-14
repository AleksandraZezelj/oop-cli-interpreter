#include "Executor.h"
#include "Exceptions.h"
#include "Commands.h"

#include <iostream>

string Executor::promptSymbol = "$ ";
vector<string> Executor::history;
vector<ParsedCommand> Executor::historyCommands;
bool Executor::resetPrompt = false;

Executor::Executor()
	: program(new Program()),
	parser(new Parser()),
	reader(new ConsoleReader()),
	Line(""),
	printerFromBatch(false),
	printer(nullptr)
{}

Executor::~Executor() {
	delete parser;
	delete program;
	delete reader;
	
};

void Executor::run() {
	while (true) {

		vector<ParsedCommand> commands;

		// readAndParse puni vektor i radi validaciju
		if (!readAndParse(commands)) {

			if (reader->isEof()) break;
			continue;
		}
		executePipeline(commands);
		
	}

}

bool Executor::readAndParse(vector<ParsedCommand> & commands) {
	string line;

	cout << promptSymbol;

	if (resetPrompt == true) {
		promptSymbol = "$ ";
		resetPrompt = false;
	}

	line = reader->getLine();
	history.push_back(line);

	try {
		commands = parser->parsePipeline(line);

		for(ParsedCommand& pc : commands){
			validateCommand(pc);
		}

	}
	catch (const CommandException& e) {
		cerr << e.getMessage() << endl;
		return false;
	}
	
	return true;
}

void Executor::executePipeline(vector<ParsedCommand>& commands) {
	string pipeBuffer = "";

	for (int i = 0; i < commands.size(); i++) {
		try {
			
			Command* cmd = createCommand(commands[i]);
			
			if (cmd == nullptr) continue;

			if (i == 0) {
				// Kreiramo odgovarajuci Reader objekat
				cmd->setInput(getInputForCommand(commands[i], cmd));
			}
			else {
				cmd->setInput(new StringReader(pipeBuffer));
			}

			Printer* p = nullptr;

			// Ako nije poslednja komanda u pipeline-u, uvek izlaz idu u StringPrinter
			if (i < commands.size() - 1) {
				// Ako nije zadnja, saljemo izlaz u bafer za sledecu;
				pipeBuffer = "";
				p = new StringPrinter(pipeBuffer);
			}
			// Ako jeste poslednja, ali imamo printer iz Batch-a i komanda nema svoju redirekciju
			else if (printerFromBatch && commands[i].outputFileName == "") {
				p = printer;
			}
			else {
				// Ako je zadnja ide na krajnju destinaciju
				p = getPrinterForCommand(commands[i]);
			}
	
			program->add(cmd);

			program->setPrinter(p);

			while (program->hasNext())
				program->executeNext();

			// resetProgram brise Command 
			program->resetProgram();

			// StringPrinter puni pipeBuffer tek kad se unisti
			// Brisemo p samo ako ga nismo dobili iz Batch-a
			if(p != this->printer && p != nullptr){
				delete p;
			}
			printerFromBatch = false;
		}

		catch (const FileException& e) {

			cerr << e.getMessage() << endl;

		}
		catch (const CommandException& e) {

			cerr << e.getMessage() << endl;

		}
	}
	// Resetujemo podatke za printer koje smo dobili od Batch-a
	this->printer = nullptr;
	printerFromBatch = false;
}

Reader* Executor::getInputForCommand(ParsedCommand& parsedCommand, Command* cmd) {
	Reader* r = nullptr;
	if (parsedCommand.CommandName == "echo" || parsedCommand.CommandName == "wc" 
		|| parsedCommand.CommandName == "head" || parsedCommand.CommandName == "tr") {

		// Komanda brise input
		r = createInput(&parsedCommand);
		cmd->setInput(r);
	}
	return r;
}

Command* Executor::createCommand(ParsedCommand& parsedCommand) {
	if (parsedCommand.CommandName == "echo") {
		return new Echo(parsedCommand.options);
	}
	if (parsedCommand.CommandName == "wc") {
		return new Wc(parsedCommand.options);
	}
	if (parsedCommand.CommandName == "time") {
		return new Time(parsedCommand.options);
	}
	if (parsedCommand.CommandName == "date") {
		return new Date();
	}
	if (!parsedCommand.argumentIsQuoted && parsedCommand.CommandName == "touch") {
		return new Touch(parsedCommand.argument);
	}
	if (!parsedCommand.argumentIsQuoted && parsedCommand.CommandName == "truncate") {
		return new Truncate(parsedCommand.argument);
	}
	if (!parsedCommand.argumentIsQuoted && parsedCommand.CommandName == "rm") {
		return new Rm(parsedCommand.argument);
	}
	if (parsedCommand.CommandName == "head") {
		if (parsedCommand.numFromOption == -1) throw missingOption();
		return new Head(parsedCommand.numFromOption);
	}
	if (parsedCommand.CommandName == "tr") {
		return new Tr(parsedCommand.trWhatString, parsedCommand.replacementString);
	}
	if (parsedCommand.CommandName == "prompt") {
		return new Prompt(parsedCommand.argument);
	}
	if (!parsedCommand.argumentIsQuoted && parsedCommand.CommandName == "batch") {
		return new Batch(parsedCommand.argument);
	}
	
	return nullptr;
}

void Executor::validateCommand(ParsedCommand& parsedCommand) {
	if (parsedCommand.CommandName != "echo" && parsedCommand.CommandName != "touch" &&
		parsedCommand.CommandName != "time" && parsedCommand.CommandName != "date" &&
		parsedCommand.CommandName != "wc" && parsedCommand.CommandName != "truncate" 
		&& parsedCommand.CommandName != "rm" && parsedCommand.CommandName != "head"
		&& parsedCommand.CommandName != "tr" && parsedCommand.CommandName != "prompt"
		&& parsedCommand.CommandName != "batch")
		throw CommandName(parsedCommand.CommandName);
}

Reader* Executor::createInput(ParsedCommand* parsedCommand) {
	if (!parsedCommand->hasArgument && !parsedCommand->inputFileName.empty()) {
		inputType = "file";
		return new FileReader(parsedCommand->inputFileName);
	}
	if (!parsedCommand->hasArgument) {
		inputType = "console";
		return new ConsoleReader();
	}
	if (parsedCommand->argumentIsQuoted) {
		inputType = "string";
		return new StringReader(parsedCommand->argument);
	}
	else {
		inputType = "file";
		return new FileReader(parsedCommand->argument);
	}
}

void Executor::setPrinter(Printer * p) {
	printerFromBatch = true;
	printer = p;
}

Printer* Executor::getPrinterForCommand(ParsedCommand& parsedCommand) {
	if (parsedCommand.outputFileName == "") {
		return new ConsolePrinter();
	}

	return new FilePrinter(parsedCommand.outputFileName, parsedCommand.appendMode);
}

void Executor::executeLine(string line) {
	if (line.empty()) return;
	history.push_back(line);

	try {
		vector<ParsedCommand>commands = parser->parsePipeline(line);
		for (ParsedCommand& pc : commands) {
			validateCommand(pc);
		}
		
		executePipeline(commands);
		
	}
	catch (const CommandException& e) {
		cerr << e.getMessage() << endl;
	}

}

ParsedCommand Executor::executeLast() {
	ParsedCommand pc;

	for (int i = historyCommands.size() - 1; i >= 0; i--) {
		
		pc = historyCommands[i];
		break;
		
	}

	return pc;
}



