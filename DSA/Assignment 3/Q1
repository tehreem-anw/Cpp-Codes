#include <iostream>
#include <string>

using namespace std;

struct Slot {
    string word;
    int probes;
    bool occupied;
    Slot() : word(""), probes(0), occupied(false) {}
};

class HashTable {
private:
    Slot* table;
    int tableSize;
    int count;
    int S;

    int getSumOfDigits(string rollNo) {
        int sum = 0;
        for (int i = 0; i < rollNo.length(); i++) {
            if (rollNo[i] >= '0' && rollNo[i] <= '9') {
                sum += (rollNo[i] - '0');
            }
        }
        return sum;
    }

    int computeKey(string w) {
        int asciiSum = 0;
        for (int i = 0; i < w.length(); i++) {
            asciiSum += (int)w[i];
        }
        return asciiSum + S;
    }

    int h1(int key) { return key % tableSize; }
    int h2(int key) { return 7 - (key % 7); }

    bool isPrime(int n) {
        if (n <= 1) return false;
        for (int i = 2; i * i <= n; i++) {
            if (n % i == 0) return false;
        }
        return true;
    }

    int nextPrime(int n) {
        while (!isPrime(n)) n++;
        return n;
    }

    void resize() {
        int oldSize = tableSize;
        Slot* oldTable = table;

        tableSize = nextPrime(2 * oldSize + 1);
        table = new Slot[tableSize];
        count = 0;

        // Rehash existing words
        for (int i = 0; i < oldSize; i++) {
            if (oldTable[i].occupied) {
                insert(oldTable[i].word);
            }
        }
        delete[] oldTable;
    }

public:
    HashTable(string rollNo, int initialSize = 20) {
        S = getSumOfDigits(rollNo);
        tableSize = initialSize;
        count = 0;
        table = new Slot[tableSize];
    }

    ~HashTable() {
        delete[] table;
    }

    void insert(string word) {
        int key = computeKey(word);
        int hash1 = h1(key);
        int hash2 = h2(key);

        for (int i = 0; i < tableSize; i++) {
            int idx = (hash1 + i * hash2) % tableSize;
            if (!table[idx].occupied) {
                table[idx].word = word;
                table[idx].probes = i + 1;
                table[idx].occupied = true;
                count++;
                break;
            }
        }

        if ((double)count / tableSize > 0.7) {
            resize();
        }
    }

    void search(string word) {
        int key = computeKey(word);
        int hash1 = h1(key);
        int hash2 = h2(key);

        for (int i = 0; i < tableSize; i++) {
            int idx = (hash1 + i * hash2) % tableSize;
            if (!table[idx].occupied) break;
            if (table[idx].word == word) {
                cout << "Search '" << word << "': Found at index " << idx 
                     << " in " << (i + 1) << " probe(s)." << endl;
                return;
            }
        }
        cout << "Search '" << word << "': not memorized" << endl;
    }

    void display() {
        cout << "--- Hash Table ---" << endl;
        for (int i = 0; i < tableSize; i++) {
            if (table[i].occupied) {
                cout << "Index " << i << ": " << table[i].word 
                     << " | Length: " << table[i].word.length() 
                     << " | Probes: " << table[i].probes << endl;
            }
        }
        cout << "Table Size: " << tableSize << endl;
        cout << "Total Words: " << count << endl;
        cout << "Load Factor: " << (double)count / tableSize << endl;
        cout << "------------------" << endl;
    }
};

// Counting sort subroutine for Radix Sort (stable)
void countSortByLength(string arr[], int n, int exp) {
    string* output = new string[n];
    int count[10] = {0};

    for (int i = 0; i < n; i++)
        count[(arr[i].length() / exp) % 10]++;

    for (int i = 1; i < 10; i++)
        count[i] += count[i - 1];

    for (int i = n - 1; i >= 0; i--) {
        int digit = (arr[i].length() / exp) % 10;
        output[count[digit] - 1] = arr[i];
        count[digit]--;
    }

    for (int i = 0; i < n; i++)
        arr[i] = output[i];

    delete[] output;
}

void radixSort(string arr[], int n) {
    int maxLen = 0;
    for (int i = 0; i < n; i++) {
        if ((int)arr[i].length() > maxLen)
            maxLen = arr[i].length();
    }

    for (int exp = 1; maxLen / exp > 0; exp *= 10) {
        countSortByLength(arr, n, exp);
    }
}

int main() {
    string rollNumber = "25K-0667";
    int n = 10;
    string words[10] = {
        "Kindness", "Politeness", "Understandable", "Empathy", "Knowledge",
        "Gratitude", "Patience", "Righteous", "Appreciate", "Easy"
    };

    radixSort(words, n);

    HashTable ht(rollNumber, 20);
    for (int i = 0; i < n; i++) {
        ht.insert(words[i]);
    }

    ht.display();
    ht.search("Empathy");
    ht.search("Courage");

    return 0;
}
