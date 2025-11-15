#include "ConcreteListFactory.h"
#include "DoublyLinkedList.h"

// Zwraca nową instancję implementacji listy działającej na stercie.
std::unique_ptr<IList> ConcreteListFactory::createList() const {
    return std::make_unique<DoublyLinkedList>();
}

// Zwraca iterator ustawiony na początek przekazanej listy.
ListIterator ConcreteListFactory::createBegin(const IList& list) const {
    return ListIterator(list.headRaw());
}
