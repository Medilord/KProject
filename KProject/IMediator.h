

#ifndef IMEDIATOR_H
#define IMEDIATOR_H
#include <string>
#include "IComponent.h"

class IMediator {

public:
	
	static enum class Event {
		NONE,
		ADD,
		DELETE,
		FIND
	};
		
	virtual void runEvent(const Event& event){}


    virtual ~IMediator() = default;

};


#endif // !IMEDIATOR_H

