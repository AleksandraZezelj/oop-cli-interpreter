#pragma once
#include "Printer.h"
#include "Program.h"
#include "Parser.h"
#include "Reader.h"
#include "ParsedCommand.h"


using namespace std;

// Executor: glavna klasa koja izvrsava komande.
class Executor {
public:

	Executor();
	~Executor();

	// run: glavna petlja programa koja cita komande sa standardnog ulaza
	void run();

	void executeLine(string line);

	void setPrinter(Printer* p);

	static string promptSymbol;

	static bool resetPrompt;

private:
	Reader* reader;
	Program* program;
	Parser* parser;
	Printer* printer;

	string Line;

	string inputType = "";


	// createInput: kreira Reader objekat prema tipu inputa (console/file/string)
	Reader* createInput(ParsedCommand* parsedCommand);

	// createCommand: kreira objekat komande
	Command* createCommand(ParsedCommand& parsedCommand);

	// validateCommand: proverava da li komanda postoji
	void validateCommand(ParsedCommand& parsedCommand);

	// readAndParse: cita liniju i validira komandu
	bool readAndParse(vector<ParsedCommand>& commands);

	// getInputForCommand: povezuje Reader sa komandom ako je potrebno
	Reader* getInputForCommand(ParsedCommand& parsedCommand, Command* cmd);

	Printer* getPrinterForCommand(ParsedCommand& parsedCommand);

	void executePipeline(vector<ParsedCommand>& commands);

	bool printerFromBatch;

	static vector<string> history;
	static vector<ParsedCommand> historyCommands;

	ParsedCommand executeLast();
};



