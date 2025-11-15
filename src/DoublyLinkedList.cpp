#include "DoublyLinkedList.h"
#include "Node.h"

// --- Dodawanie elementu na początek ---
void DoublyLinkedList::pushFront(int value) {
    // 1) Alokuj nowy węzeł, ustaw go jako poprzednik dawnej głowy
    Node* n = new Node{value, nullptr, head_};
    // 2) Jeżeli lista nie była pusta – podłącz prev w starej głowie
    if (head_) head_->prev = n; else tail_ = n; // kiedy lista była pusta, tail wskazuje na nowy węzeł
    // 3) Ustaw nową głowę
    head_ = n;
    ++size_;
}

// --- Dodawanie elementu na koniec ---
void DoublyLinkedList::pushBack(int value) {
    // 1) Alokuj nowy węzeł i podepnij go za obecnym ogonem
    Node* n = new Node{value, tail_, nullptr};
    // 2) Aktualizuj połączenia zależnie od pustej listy
    if (tail_) tail_->next = n; else head_ = n; // jeżeli lista była pusta – head = nowy węzeł
    // 3) Nowy ogon to n
    tail_ = n;
    ++size_;
}

// --- Wstawianie pod indeks ---
void DoublyLinkedList::insertAt(std::size_t index, int value) {
    // Indeks może być równy size_ (wstawienie na koniec).
    if (index > size_) throw std::out_of_range("insertAt: index > size");
    if (index == 0)       return pushFront(value);
    if (index == size_)   return pushBack(value);

    // 1) Znajdź węzeł obecnie stojący na pozycji index
    Node* cur = nodeAt(index);
    // 2) Wstaw nowy węzeł pomiędzy prev(cur) a cur
    Node* prev = cur->prev;
    Node* n = new Node{value, prev, cur};
    prev->next = n;
    cur->prev  = n;
    ++size_;
}

// --- Usuwanie z początku ---
void DoublyLinkedList::popFront() {
    if (!head_) throw std::out_of_range("popFront: empty list");
    // 1) Zapamiętaj starą głowę i przesuń head do następnego węzła
    Node* n = head_;
    head_ = head_->next;
    // 2) Zaktualizuj powiązania; jeśli lista się wyzerowała – wyzeruj tail
    if (head_) head_->prev = nullptr; else tail_ = nullptr;
    // 3) Zwolnij pamięć starej głowy
    delete n;
    --size_;
}

// --- Usuwanie z końca ---
void DoublyLinkedList::popBack() {
    if (!tail_) throw std::out_of_range("popBack: empty list");
    // 1) Zapamiętaj stary ogon i przesuń tail do poprzednika
    Node* n = tail_;
    tail_ = tail_->prev;
    // 2) Zaktualizuj powiązania; jeśli lista była jednoelementowa – wyzeruj head
    if (tail_) tail_->next = nullptr; else head_ = nullptr;
    // 3) Zwolnij pamięć starego ogona
    delete n;
    --size_;
}

// --- Usuwanie pod indeksem ---
void DoublyLinkedList::eraseAt(std::size_t index) {
    if (index >= size_) throw std::out_of_range("eraseAt: index >= size");
    if (index == 0)            return popFront();
    if (index == size_ - 1)    return popBack();

    // 1) Zlokalizuj węzeł do usunięcia
    Node* cur = nodeAt(index);
    Node* p = cur->prev;
    Node* n = cur->next;
    // 2) Przepnij sąsiadów i usuń cur
    p->next = n;
    n->prev = p;
    delete cur;
    --size_;
}

// --- Wypisywanie od początku ---
void DoublyLinkedList::print() const {
    std::cout << "[";
    for (auto it = begin(); it != end(); ++it) {
        std::cout << *it;               // wypisz bieżącą wartość
        ListIterator next = it; ++next; // zajrzyj w kolejny iterator by zdecydować o przecinku
        if (next != end()) std::cout << ", ";
    }
    std::cout << "]\n";
}

// --- Wypisywanie od końca ---
void DoublyLinkedList::printReverse() const {
    std::cout << "[";
    for (auto it = rbegin(); it != rend(); --it) {
        std::cout << *it;
        ListIterator prev = it; --prev;
        if (prev != rend()) std::cout << ", ";
    }
    std::cout << "]\n";
}

// --- Czyszczenie całej listy (O(n)) ---
void DoublyLinkedList::clear() noexcept {
    Node* cur = head_;
    while (cur) {
        Node* next = cur->next; // zapamiętaj kolejny węzeł
        delete cur;             // zwolnij bieżący
        cur = next;             // idź dalej
    }
    head_ = tail_ = nullptr;
    size_ = 0;
}

// --- Następnik względem indeksu ---
std::optional<int> DoublyLinkedList::nextOf(std::size_t index) const {
    if (index >= size_) throw std::out_of_range("nextOf: index >= size");
    Node* cur = nodeAt(index);
    if (cur && cur->next) return cur->next->value;
    return std::nullopt; // brak następnego
}

// --- Poprzednik względem indeksu ---
std::optional<int> DoublyLinkedList::prevOf(std::size_t index) const {
    if (index >= size_) throw std::out_of_range("prevOf: index >= size");
    Node* cur = nodeAt(index);
    if (cur && cur->prev) return cur->prev->value;
    return std::nullopt; // brak poprzedniego
}

// --- Dostęp do węzła o danym indeksie ---
IList::Node* DoublyLinkedList::nodeAt(std::size_t index) const {
    if (index >= size_) throw std::out_of_range("nodeAt: index >= size");
    // Heurystyka: wybierz kierunek przejścia zależnie od położenia index
    if (index < size_ / 2) {
        Node* cur = head_;
        for (std::size_t i = 0; i < index; ++i) cur = cur->next;
        return cur;
    } else {
        Node* cur = tail_;
        for (std::size_t i = size_ - 1; i > index; --i) cur = cur->prev;
        return cur;
    }
}
