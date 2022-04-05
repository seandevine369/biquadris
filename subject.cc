#include "subject.h"
#include "observer.h"

#include <vector>
#include <memory>
#include <algorithm>

using namespace std;

void Subject::notifyObservers() {
  for (auto &p : obs) {
    p->notify();
  }
}

void Subject::attach(std::shared_ptr<Observer> p) {
  obs.emplace_back(p);
}

void Subject::detach(std::shared_ptr<Observer> p) {
  auto eraseObs = find(obs.begin(), obs.end(), p);
  if (eraseObs != obs.end()) {
    obs.erase(find(obs.begin(), obs.end(), p));
  }
}

Subject::~Subject() {}
