#pragma once
#include <memory>
#include "IList.h"
#include "ListIterator.h"

/**
 * @file ListFactory.h
 * @brief Abstrakcyjna fabryka do tworzenia list i iteratorów.
 * Wzorzec Factory pozwala oddzielić tworzenie obiektów od ich używania.
 */
class ListFactory {
public:
    virtual ~ListFactory() = default;

    /** Utwórz nową, pustą listę dwukierunkową. */
    virtual std::unique_ptr<IList> createList() const = 0;

    /** Utwórz iterator ustawiony na początek danej listy. */
    virtual ListIterator createBegin(const IList& list) const = 0;

    /** Utwórz iterator końcowy (nullptr oznacza koniec). */
    virtual ListIterator createEnd(const IList& /*list*/) const { return ListIterator(nullptr); }
};
