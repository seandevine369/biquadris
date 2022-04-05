#ifndef SUBJECT_H_
#define SUBJECT_H_

#include <vector>
#include <memory>

class Observer;

class Subject {
	std::vector<std::shared_ptr<Observer>> obs;

	public:
	void attach(std::shared_ptr<Observer>);
	void detach(std::shared_ptr<Observer>);
	virtual ~Subject() = 0;
	void notifyObservers();

};

#endif
