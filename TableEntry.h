#ifndef TABLEENTRY_H
#define TABLEENTRY_H

#include <ostream>
#include <string>

template <typename V>
class TableEntry {
    public:
        std::string key;
        V value;

        TableEntry() : key(""), value{} {}

        explicit TableEntry(std::string key) : key(key), value{} {}

        TableEntry(std::string key, V value) : key(key), value(value) {}

        friend bool operator==(const TableEntry<V>& te1, const TableEntry<V>& te2) {
            return te1.key == te2.key;
        }

        friend bool operator!=(const TableEntry<V>& te1, const TableEntry<V>& te2) {
            return te1.key != te2.key;
        }

        friend std::ostream& operator<<(std::ostream& out, const TableEntry<V>& te) {
            out << "('" << te.key << "' => " << te.value << ")";
            return out;
        }
};

#endif
