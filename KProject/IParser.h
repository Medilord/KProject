
#ifndef IPARSER_H
#define IPARSER_H
#include "IComponent.h"
#include "IRecord.h"
#include <string>
#include <regex>

class IParser : IComponent {
public:
	virtual IRecord* parse(const std::string& line);
	//virtual bool isValid(const std::string& line);
};


#endif // !IPARSER_H
