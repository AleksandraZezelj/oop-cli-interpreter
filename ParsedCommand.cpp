#include "ParsedCommand.h"

ParsedCommand::ParsedCommand()
	: argument("")
	, hasArgument(false)
	, argumentIsQuoted(false)
	,numFromOption(-1)
	,replacementString("")
	, trWhatString("")
	, outputFileName("")
	, inputFileName("")
	,appendMode(true)
{}
