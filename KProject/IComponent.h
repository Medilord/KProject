

#ifndef ICOMPONENT_H
#define ICOMPONENT_H

class IMediator;

class IComponent {

	IMediator* mediator;

public:
	
	virtual void setMediator(IMediator* mediator);
	//virtual void execute() {}
	
};



#endif // !ICOMPONENT_H
