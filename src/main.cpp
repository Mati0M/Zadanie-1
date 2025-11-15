#include <iostream>
#include <stdexcept>
#include "ConcreteListFactory.h"
#include "DoublyLinkedList.h"

/**
 * @file main.cpp
 * @brief Prosty program testujący działanie metod listy dwukierunkowej.
 * Testujemy dodawanie/usuwanie, wstawianie, wypisywanie, next/prev oraz czyszczenie.
 */
int main() {
    try {
        ConcreteListFactory factory;     // Fabryka obiektów
        auto list = factory.createList(); // Utworzenie pustej listy

        // ---- Testy dodawania ----
        list->pushFront(3);           // [3]
        list->pushBack(5);            // [3,5]
        list->pushFront(1);           // [1,3,5]
        list->insertAt(1, 2);         // [1,2,3,5]
        list->insertAt(list->size(), 8); // [1,2,3,5,8]

        std::cout << "Lista: ";
        list->print(); // [1,2,3,5,8]

        std::cout << "Lista (odwrotnie): ";
        list->printReverse(); // [8,5,3,2,1]

        // ---- Testy next/prev względem indeksu ----
        std::cout << "Następny po index 2: ";
        if (auto n = list->nextOf(2)) std::cout << *n << "\n"; else std::cout << "brak\n";

        std::cout << "Poprzedni przed index 2: ";
        if (auto p = list->prevOf(2)) std::cout << *p << "\n"; else std::cout << "brak\n";

        // ---- Testy usuwania ----
        list->popFront(); // [2,3,5,8] -> usunięto 1
        list->popBack();  // [2,3,5]   -> usunięto 8
        list->eraseAt(1); // [2,5]     -> usunięto 3

        std::cout << "Po usuwaniu: ";
        list->print(); // [2,5]

        // ---- Test iteratora utworzonego przez fabrykę ----
        auto it = factory.createBegin(*list);
        std::cout << "Iteracja: [";
        for (; it != ListIterator(); ++it) { // ListIterator() == end()
            std::cout << *it;
            auto peek = it; ++peek;
            if (peek != ListIterator()) std::cout << ", ";
        }
        std::cout << "]\n";

        // ---- Czyszczenie całej listy ----
        list->clear();
        std::cout << "Po clear(): ";
        list->print(); // []

        // ---- Sprawdzenie wyjątków ----
        try { list->popFront(); } 
        catch (const std::exception& e) { 
            std::cout << "Oczekiwany wyjątek: " << e.what() << "\n"; 
        }

    } catch (const std::exception& e) {
        std::cerr << "Błąd krytyczny: " << e.what() << "\n";
        return 1;
    }
    return 0;
}
