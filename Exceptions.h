#pragma once
#include <string>
using namespace std;

class CommandException {
public:
	CommandException();

	// getMessage: vraca poruku o gresci
	virtual string getMessage() const = 0;

};

// CommandName: izuzetak koji se baca kada nepoznata komanda bude pozvana
class CommandName : public CommandException {
public:
	CommandName(string name);

	virtual string getMessage() const override;
private:
	string name;
};

// CommandOption: izuzetak koji se baca kada komanda dobije nepoznatu opciju
class CommandOption : public CommandException {
public:
	CommandOption(string option);

	virtual string getMessage() const override;
protected:
	string option;
};

// InvalidOptionValue: izuzetak koji se baca kada se uz opciju nadje nevalidna vrednost
class InvalidOptionValue : public CommandOption {
public:
	InvalidOptionValue(string option);

	virtual string getMessage() const override;
};

// missingOption: izuzetak koji se baca kada komandi nije data opcija, a ona mora da je ima
class missingOption : public CommandOption {
public:
	missingOption(string option = "");

	virtual string getMessage() const override;
};

// FileException: izuzetak koji se baca kada postoji problem sa fajlom
class FileException : public CommandException {
public:
	FileException(string filename);

	virtual string getMessage() const override;
private:
	string filename;
};

class SemanticError : public CommandException {
public:
	SemanticError(string text);

	virtual string getMessage() const override;
protected:
	string text;
};

class PipelineInputOutputError : public CommandException {
public:
	PipelineInputOutputError(string text);

	virtual string getMessage() const override;
protected:
	string text;
};

class PipelineFirstCommand : public CommandException {
public:
	PipelineFirstCommand(string text);

	virtual string getMessage() const override;
protected:
	string text;
};