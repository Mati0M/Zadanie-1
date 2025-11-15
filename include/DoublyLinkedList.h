#pragma once
#include "IList.h"
#include "ListIterator.h"
#include <iostream>
#include <stdexcept>

/**
 * @file DoublyLinkedList.h
 * @brief Implementacja listy dwukierunkowej działającej na stercie.
 * Zawiera metody dodawania/usuwania, wypisywania, czyszczenia oraz pomocnicze iteratory.
 */
class DoublyLinkedList : public IList {
public:
    DoublyLinkedList() = default;
    ~DoublyLinkedList() override { clear(); } // zwolnij całą pamięć

    // --- Dodawanie ---
    void pushFront(int value) override;
    void pushBack(int value) override;
    void insertAt(std::size_t index, int value) override;

    // --- Usuwanie ---
    void popFront() override;
    void popBack() override;
    void eraseAt(std::size_t index) override;

    // --- Prezentacja ---
    void print() const override;
    void printReverse() const override;

    // --- Porządkowanie ---
    void clear() noexcept override;

    // --- Informacje ---
    std::size_t size() const noexcept override { return size_; }

    // --- Sąsiedzi ---
    std::optional<int> nextOf(std::size_t index) const override;
    std::optional<int> prevOf(std::size_t index) const override;

    // --- Iteratory użytkowe ---
    ListIterator begin() const { return ListIterator(head_); }
    ListIterator end()   const { return ListIterator(nullptr); }
    ListIterator rbegin() const { return ListIterator(tail_); }
    ListIterator rend()   const { return ListIterator(nullptr); }

    // --- Surowe wskaźniki (dla fabryki/iteratora) ---
    Node* headRaw() const noexcept override { return head_; }
    Node* tailRaw() const noexcept override { return tail_; }

private:
    Node* head_{nullptr};  ///< pierwszy węzeł
    Node* tail_{nullptr};  ///< ostatni węzeł
    std::size_t size_{0};  ///< rozmiar listy

    /** Pomocniczo: zwraca wskaźnik na węzeł o podanym indeksie (O(n)); rzuca out_of_range. */
    Node* nodeAt(std::size_t index) const;
};
