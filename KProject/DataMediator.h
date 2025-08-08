

#ifndef DATAMEDIATOR_H
#define DATAMEDIATOR_H
#include <string>

#include "IComponent.h"
#include "IMediator.h"

#include "IButton.h"
#include "ITextField.h"
#include "IParser.h"
#include "IBook.h"
#include "IRecord.h"
#include "IGUI.h"

class DataMediator : public IMediator {

private:
	enum class ErrorType {
		NONE,
		PARSE_ERROR,
		ADD_ERROR,
		DELETE_ERROR,
		FIND_ERROR,
	};

	IButton* Button;
	ITextField* Textfield;
	IParser* Parser;
	IBook<IRecord>* Book;
	IMediator::Event event;
	IGUI* GUI;

	//IComponent* storage2;


public:

	void runEvent(const Event& event) override;

	DataMediator(IButton* button, ITextField* textfield, IParser* parser, IBook<IRecord>* book);

	void onButton(const Event& event);
	void onTextField();
	void onParser(const std::string& line);
	void onBook(const IRecord* rec);

	void onReport();
	void onSave(const std::string& filename);
	void onLoad(const std::string& filename);

	void onError(const ErrorType error);

};

#endif // !DATAMEDIATOR_H

