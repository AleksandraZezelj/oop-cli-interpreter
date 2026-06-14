#include "Exceptions.h"
#include <sstream>

CommandException::CommandException(){}

CommandName::CommandName(string name) 
	:name(name)
{}

string CommandName::getMessage() const {
	stringstream ss;
	ss << "Unknown command: " << name << endl;
	return ss.str();
}

CommandOption::CommandOption(string option)
	:option(option)
{}

string CommandOption::getMessage() const {
	stringstream ss;
	ss << "Unknown option: " << option << endl;
	return ss.str();
}

InvalidOptionValue::InvalidOptionValue(string option)
	:CommandOption(option)
{}

string InvalidOptionValue::getMessage() const {
	stringstream ss;
	ss << "Value in option '" << option << "' is invalid or exceeds 5 digits." <<endl;
	return ss.str();
}

missingOption::missingOption(string option) 
	:CommandOption(option)
{}

string missingOption::getMessage() const {
	stringstream ss;
	ss << "The command requires an option." << endl;
	return ss.str();
}

FileException::FileException(string filename)
	:filename(filename)
{}

string FileException::getMessage() const {
	stringstream ss;
	ss << "File error: could not create/access file or file already exists '" << filename << "'" << endl;
	return ss.str();
}

SemanticError::SemanticError(string text) 
	:text(text)
{}

string SemanticError::getMessage() const {
	stringstream ss;
	ss << "SemanticError '" << text << "' ." << endl;
	return ss.str();
}

PipelineInputOutputError::PipelineInputOutputError(string text)
	:text(text)
{
}

string PipelineInputOutputError::getMessage() const {
	stringstream ss;
	ss << "The command in the pipeline must not have an input / output: '" << text << "' ." << endl;
	return ss.str();
}

PipelineFirstCommand::PipelineFirstCommand(string text)
	:text(text)
{
}

string PipelineFirstCommand::getMessage() const {
	stringstream ss;
	ss << "The '"<< text <<"'command cannot receive input from the pipeline." << endl;
	return ss.str();
}