bin/testHashTable: testHashTable.cpp Dict.h  TableEntry.h HashTable.h
	mkdir -p bin
	g++ -o bin/testHashTable testHashTable.cpp

clean:
	rm -rf *.o *.gch *.pch bin	
