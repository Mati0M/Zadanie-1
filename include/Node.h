#pragma once
#include <cstddef>
#include "IList.h"

/**
 * @file Node.h
 * @brief Definicja wewnętrznego węzła listy dwukierunkowej.
 * Klasa DoublyLinkedList alokuje/zwalnia węzły na stercie (new/delete).
 */
struct IList::Node {
    int value{};          ///< Przechowywana wartość.
    Node* prev{nullptr};  ///< Wskaźnik na poprzedni węzeł.
    Node* next{nullptr};  ///< Wskaźnik na następny węzeł.
};
