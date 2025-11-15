#pragma once
#include <cstddef>
#include <optional>

/**
 * @file IList.h
 * @brief Interfejs listy dwukierunkowej typu int (API wykorzystywane w projekcie).
 * Każda klasa implementująca ten interfejs powinna działać na stercie.
 */
class IList {
public:
    virtual ~IList() = default;

    // --- Metody dodawania ---
    /** Dodaj element na początek listy. */
    virtual void pushFront(int value) = 0;
    /** Dodaj element na koniec listy. */
    virtual void pushBack(int value) = 0;
    /** Dodaj element pod wskazany indeks (0..size). Rzuca out_of_range gdy index > size. */
    virtual void insertAt(std::size_t index, int value) = 0;

    // --- Metody usuwania ---
    /** Usuń element z początku listy. Rzuca out_of_range, gdy pusta. */
    virtual void popFront() = 0;
    /** Usuń element z końca listy. Rzuca out_of_range, gdy pusta. */
    virtual void popBack() = 0;
    /** Usuń element pod wskazanym indeksem. Rzuca out_of_range, gdy index >= size. */
    virtual void eraseAt(std::size_t index) = 0;

    // --- Wyświetlanie / wypisywanie ---
    /** Wyświetl całą listę od head do tail (na std::cout). */
    virtual void print() const = 0;
    /** Wyświetl listę w odwrotnej kolejności (od tail do head). */
    virtual void printReverse() const = 0;

    // --- Porządkowanie ---
    /** Wyczyść całą listę i zwolnij pamięć. */
    virtual void clear() noexcept = 0;

    // --- Informacyjne ---
    /** Liczba elementów w liście. */
    virtual std::size_t size() const noexcept = 0;

    // --- Sąsiedzi względem indeksu ---
    /** Zwraca wartość elementu po index (index+1) lub std::nullopt, jeśli nie istnieje. */
    virtual std::optional<int> nextOf(std::size_t index) const = 0;

    /** Zwraca wartość elementu przed index (index-1) lub std::nullopt, jeśli nie istnieje. */
    virtual std::optional<int> prevOf(std::size_t index) const = 0;

    // --- Wsparcie dla iteratora/fabryki: surowe wskaźniki do końców listy ---
    struct Node; // forward-declaration węzła
    virtual Node* headRaw() const noexcept = 0;
    virtual Node* tailRaw() const noexcept = 0;
};
