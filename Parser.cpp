#include "Parser.h"
#include "Exceptions.h"


Parser::Parser() {}

// tokenize: deli liniju na token-e postujuci navodnike
vector<string> Parser::tokenize(string line) {
	vector<string>tokens;
	string current;
	bool inQuotes = false;

	for (char c : line) {
		if (c == '"') {
			inQuotes = !inQuotes;
			current.push_back(c);
		}

		else if (isspace(c)) {
			if (!current.empty() && !inQuotes) {
				tokens.push_back(current);
				current.clear();
			}
			else if (inQuotes) {
				current.push_back(c);
			}
		}
		else {
			current.push_back(c);
		}
	}
	if (!current.empty()) {
		tokens.push_back(current);
	}
	return tokens;
	
}

ParsedCommand Parser::parseCommand(string line) {
	ParsedCommand result;

	handleRedirection(line, result);

	vector<string>tokens = tokenize(line);

	if (tokens.empty()) {
		throw CommandName("");
	}

	result.CommandName = tokens[0];

	int argCounter = 0;

	for (int i = 1; i < tokens.size(); i++) {

		// Tokeni koji pocinju sa '-' su opcije
		if (tokens[i][0] == '-') { 
			
			if(result.CommandName == "tr" && tokens[i].size() > 2 && tokens[i][1] == '"' && tokens[i].back()) {
				string whatWithQuotes = tokens[i];

				result.trWhatString = whatWithQuotes.substr(2, whatWithQuotes.size() - 3);
			}

			else
				result.options.push_back(tokens[i]);

			//Provera za head komandu ako opcija pocinje sa "-n"
			if (result.CommandName == "head" && tokens[i].length() > 2 && tokens[i][1] == 'n') {

				handleHead(tokens[i], result);
			}

		}

		else {
			argCounter++;
			if (result.CommandName == "tr") {
				handleTrArgument(tokens[i], result, argCounter);
			}
			else{
				result.argument = tokens[i];
				result.hasArgument = true;
			}
		}
		
	}

	// Skidanje navodnika sa glavnog argumenta (izvor podataka)
	if (!result.argument.empty() && result.argument.front() == '"' && result.argument.back() == '"') {
		result.argumentIsQuoted = true;
		result.argument = result.argument.substr(1, result.argument.size() - 2);
	}

	// Skidanje navodnika sa replacementSring-a
	result.replacementString = stripQuotes(result.replacementString);

	return result;
}

string Parser::stripQuotes(string s) {
	if (!s.empty() && s.length() >= 2 && s.front() == '"' && s.back() == '"') {
		return s.substr(1, s.size() - 2);
	}
	return s;
}


void Parser::handleRedirection(string& line, ParsedCommand& parsedCommand){
	bool inQuotes = false;
	int splitIndex = -1;

	for (int i = 0; i < line.length(); i++) {

		// Provera navodnika
		if (line[i] == '"') {
			inQuotes = !inQuotes;
		}

		// Proveravamo da li postoji redirekcija
		if (!inQuotes && (line[i] == '>' || line[i] == '<')) {
			splitIndex = i;
			break;
		}
	}
	// Ako nema redirekcije, ne treba dalje nista da radimo
	if (splitIndex == -1) return;

	// Podaci o redirekciji
	string redirection = line.substr(splitIndex);
	// Ostali podaci
	string remainder = line.substr(0, splitIndex);

	// Izdavajamo input i/ili output redirekciju
	for (int i = 0; i < redirection.length();) {

		// Proveravamo da li je output redirekcija
		if (redirection[i] == '>') {
			if (i + 1 < line.length() && redirection[i + 1] == '>') {
				parsedCommand.appendMode = true;
				parsedCommand.outputFileName = extractFileName(redirection, i + 2, i);
			}
			else {
				parsedCommand.appendMode = false;
				parsedCommand.outputFileName = extractFileName(redirection, i + 1, i);
			}
		}
		// Proveravamo da li je input redirekcija
		else if (redirection[i] == '<') {
			parsedCommand.inputFileName = extractFileName(redirection, i + 1, i);
		}
		else i++;

	}

	// Deo teksta bez redirekcije
	line = remainder;
}

string Parser::extractFileName(const string& s, int startPos, int& currPos) {
	int end = startPos;

	while (end < s.length() && s[end] != '>' && s[end] != '<') {
		end++;
	}

	// Izvlacimo podstring koji je naziv fajla
	string filename = s.substr(startPos, end - startPos);

	// Azuriramo currPos indeks da bi glavna petlja znala odakle da nastavi
	currPos = end;

	return trim(filename);
}

string Parser::trim(string s) {
	if (s.empty()) return "";

	int start = 0;
	while (start < s.length() && isspace(s[start])) start++;

	int end = s.length()-1;
	while (end >= start && isspace(s[end])) end--;

	// Ako je ceo string bio razmak
	if (start > end) return "";

	return s.substr(start, end - start + 1);

}

void Parser::handleHead(const string& token, ParsedCommand& result) {
	//Uzimamo sve karaktere posle "-n"
	string optionNumber = token.substr(2);

	//Provera da li dati broj ima najvise 5 decimalnih cifara
	if (optionNumber.length() > 5) {
		throw InvalidOptionValue(token);
	}

	// Provera da li su sve cifre
	for (char c : optionNumber) {
		if (!isdigit(c)) throw InvalidOptionValue(token);
	}

	//Konvertujemo string u broj
	result.numFromOption = stoi(optionNumber);
}

void Parser::handleTrArgument(const string& token, ParsedCommand& result, int& argCounter) {

	if (argCounter == 1 && result.trWhatString.empty()) {

		result.argument = token;
		result.hasArgument = true;
	}
	else {

		//Tekst koji koristimo u komandi tr
		result.replacementString = token;
	}
}

vector<string> Parser::splitByPipe(string line) {
	vector<string>segments;
	string current;

	bool inQuotes = false;

	for (char c : line) {
		if (c == '"') inQuotes = !inQuotes;

		if (c == '|' && !inQuotes) {
			segments.push_back(current);
			current.clear();
		}
		else {
			current.push_back(c);
		}
	}
	if (!current.empty()) segments.push_back(current);

	return segments;
}

vector<ParsedCommand> Parser::parsePipeline(string line) {
	vector<string> segments = splitByPipe(line);
	vector<ParsedCommand> commands;

	for (int i = 0; i < segments.size(); i++) {
		ParsedCommand pc = parseCommand(trim(segments[i]));

		// Zabrana duplog ulaza/izlaza
		if (i > 0) { //Ako nije prva komanda
			// Ne sme imati direktan argument (""), ni inputFileName
			if (pc.hasArgument || !pc.inputFileName.empty()) {
				throw PipelineInputOutputError(pc.hasArgument ? pc.argument : pc.inputFileName);
			}

		}

		if (i < segments.size() - 1) { // Ako nije poslednja komanda
			// Ne sme imati redirekciju, jer ide u cev (|)
			if (!pc.outputFileName.empty()) {
				throw PipelineInputOutputError(pc.outputFileName);
			}
		}

		// Specificne komande
		if (i > 0 && (pc.CommandName == "time" || pc.CommandName == "date")) {
			throw PipelineFirstCommand(pc.CommandName);
		}
		commands.push_back(pc);
	}

	return commands;
}


