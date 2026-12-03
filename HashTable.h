#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <ostream>
#include <stdexcept>
#include <string>

#include "Dict.h"
#include "TableEntry.h"
#include "../../Prac1/PRA_2627_P1/ListLinked.h"

template <typename V>
class HashTable : public Dict<V> {
    private:
        int n;
        int max;
        ListLinked<TableEntry<V>>* table;

        int h(const std::string& key) const {
            unsigned long long sum = 0;
            for (char c : key) {
                sum += static_cast<unsigned char>(c);
            }
            return static_cast<int>(sum % max);
        }

    public:
        explicit HashTable(int size) : n(0), max(size), table(nullptr) {
            if (size <= 0) {
                throw std::invalid_argument("La capacidad debe ser mayor que cero.");
            }
            table = new ListLinked<TableEntry<V>>[max];
        }

        ~HashTable() override {
            delete[] table;
        }

        int capacity() const {
            return max;
        }

        int entries() override {
            return n;
        }

        void insert(std::string key, V value) override {
            int bucket = h(key);
            TableEntry<V> keyEntry(key);

            if (table[bucket].search(keyEntry) != -1) {
                throw std::runtime_error("Key '" + key + "' already exists!");
            }

            table[bucket].prepend(TableEntry<V>(key, value));
            ++n;
        }

        V search(std::string key) override {
            int bucket = h(key);
            int pos = table[bucket].search(TableEntry<V>(key));

            if (pos == -1) {
                throw std::runtime_error("Key '" + key + "' not found!");
            }

            return table[bucket].get(pos).value;
        }

        V remove(std::string key) override {
            int bucket = h(key);
            int pos = table[bucket].search(TableEntry<V>(key));

            if (pos == -1) {
                throw std::runtime_error("Key '" + key + "' not found!");
            }

            V value = table[bucket].get(pos).value;
            table[bucket].remove(pos);
            --n;
            return value;
        }

        V operator[](std::string key) {
            return search(key);
        }

        friend std::ostream& operator<<(std::ostream& out, const HashTable<V>& ht) {
            out << "HashTable [entries: " << ht.n
                << ", capacity: " << ht.max << "]\n";
            out << "==============\n";

            for (int i = 0; i < ht.max; ++i) {
                out << "\n== Cubeta " << i << " ==\n\n";
                out << "List => [\n";

                for (int j = 0; j < ht.table[i].size(); ++j) {
                    out << "  " << ht.table[i].get(j) << '\n';
                }

                out << "]\n";
            }

            out << "\n==============\n";
            return out;
        }   
};

#endif
