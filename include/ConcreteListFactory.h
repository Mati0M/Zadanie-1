#pragma once
#include "ListFactory.h"

/**
 * @file ConcreteListFactory.h
 * @brief Konkretny wariant fabryki – tworzy DoublyLinkedList oraz iteratory do niej.
 */
class ConcreteListFactory : public ListFactory {
public:
    std::unique_ptr<IList> createList() const override;
    ListIterator createBegin(const IList& list) const override;
};
