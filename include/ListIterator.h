#pragma once
#include "IList.h"
#include <iterator>

/**
 * @file ListIterator.h
 * @brief Dwukierunkowy iterator po liście. Operuje na wskaźnikach do węzłów.
 * Zgodny z wymaganiami std::bidirectional_iterator_tag.
 */
class ListIterator {
public:
    using iterator_category = std::bidirectional_iterator_tag;
    using value_type        = int;
    using difference_type   = std::ptrdiff_t;
    using pointer           = int*;   // nieużywane (element nie jest przechowywany jako l-wartość)
    using reference         = int&;   // jw.

    ListIterator() = default;
    explicit ListIterator(IList::Node* node) : current_(node) {}

    // --- Dostęp do wartości aktualnego węzła ---
    int operator*() const { return current_->value; }

    // --- Przesuwanie do przodu (pre/post-inkrementacja) ---
    ListIterator& operator++() { if (current_) current_ = current_->next; return *this; }
    ListIterator operator++(int) { ListIterator tmp(*this); ++(*this); return tmp; }

    // --- Przesuwanie do tyłu (pre/post-dekrementacja) ---
    ListIterator& operator--() { if (current_) current_ = current_->prev; return *this; }
    ListIterator operator--(int) { ListIterator tmp(*this); --(*this); return tmp; }

    // --- Porównania ---
    bool operator==(const ListIterator& other) const { return current_ == other.current_; }
    bool operator!=(const ListIterator& other) const { return !(*this == other); }

private:
    friend class DoublyLinkedList; // lista może tworzyć iteratory na swoich węzłach
    IList::Node* current_{nullptr}; // wskaźnik na bieżący węzeł (nullptr = koniec)
};
