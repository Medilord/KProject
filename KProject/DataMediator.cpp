#include "DataMediator.h"


DataMediator::DataMediator(IButton* button, ITextField* textfield, IParser* parser, IBook<IRecord>* book)
	: Button(button), Textfield(textfield), Parser(parser), Book(book) {
}


void DataMediator::onButton(const Event& event) {
	this->event = event;

	onTextField();
}

void DataMediator::onTextField() {
	std::string line;////////////////////////////////
	// line = ..

	onParser(line);
}

void DataMediator::onParser(const std::string& line) {
	IRecord* rec;
	rec = Parser->parse(line);
	if (!rec) {
		onError(ErrorType::PARSE_ERROR);
	}
	onBook(rec);
}


void DataMediator::onBook(const IRecord* rec) {
	switch (event) {
	case Event::ADD:
		Book->add(rec);
		if (false) { //////////////////////////////////////////
			onError(ErrorType::ADD_ERROR);
		}
		break;
	case Event::DELETE:
		Book->remove(rec);
		if (false) { //////////////////////////////////////////
			onError(ErrorType::DELETE_ERROR);
		}
		break;
	case Event::FIND:
		Book->find(rec);
		if (false) { //////////////////////////////////////////
			onError(ErrorType::FIND_ERROR);
		}
		break;
	case Event::NONE:
	default:
	}


}

void DataMediator::onError(const ErrorType error) {
	switch (error)
	{//////////////////////////////////
	case ErrorType::PARSE_ERROR:

		break;
	case ErrorType::ADD_ERROR:

		break;
	case ErrorType::DELETE_ERROR:

		break;
	case ErrorType::FIND_ERROR:

		break;
	case ErrorType::NONE:
	default:
		break;
	}
}



