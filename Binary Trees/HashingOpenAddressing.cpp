#include<iostream>
using namespace std;

enum State {EMPTY, OCCUPIED, DELETED};

class OpenHashing{
    int* keys;
    State* state;
    int size;
    int count;
    int mode;

    int hash1(int key) {return key % size;}
    int hash2(int key) {return 7 - (key % 7);}

    int probe(int key, int j){
        if(mode == 1){return (hash1(key) + j);}
        if(mode == 2) {return (hash1(key) + j * j);}
        return (hash1(key) + j * hash2(key));
    }

    bool isPrime(int n){
        if(n < 2) return false;
        for(int i = 0; i*i < n; i++){
            if(n % i == 0) return false;
        }
        return true;
    }

    int nextPrime(int n){
        while(!isPrime(n)){
            n++;
        }
        return n;
    }

    void init(int s){
        keys = new int [size];
        state = new State[size];
        for(int i = 0; i < size; i++){
            state[i] = EMPTY;
        }
        count = 0;
    }
    public:
    OpenHashing(int s, int m) : size(s), mode(m){
        init(s);
    }
    ~OpenHashing(){
        delete[] keys;
        delete[] state;
    }
    double loadFactor() {return (double)count / size;}
    void rehash(){
        int oldSize = size;
        int* oldKeys = keys;
        State* oldState = state;
        size = nextPrime(2 * oldSize);
        init(size);
        for(int i = 0; i < oldSize; i++){
            if(oldState[i] == OCCUPIED){
                insert(oldKeys[i]);
                state[i] = OCCUPIED;
            }
        }
        delete[] oldKeys;
        delete[] oldState;
    }
    bool insert(int key){
        if(loadFactor() > 7.0) rehash();
        for(int j = 0; j < size; j++){
            int idx = probe(key, j);
            if(state[idx] != OCCUPIED){
                keys[idx] = key;
                state[idx] = OCCUPIED;
                count++;
                return true;
            }
        }
        cout << "Could not insert." << endl;
        return false;
    }
    int search(int key){
        for(int j = 0; j < size; j++){
            int idx = probe(key, j);
            if(state[idx] == EMPTY) return -1;
            if(state[idx] == OCCUPIED && keys[idx] == key) return idx;
        }
        return -1;
    }
    void remove(int key){
        int idx = search(key);
        if(idx == -1){
            cout << "Key not found." << endl;
            return;
        }
        state[idx] = DELETED;
        count--;
    }
    void display() {
        for (int i = 0; i < size; i++) {
            cout << "[" << i << "] ";
            if (state[i] == OCCUPIED) cout << keys[i];
            else if (state[i] == DELETED) cout << "(deleted)";
            else cout << "-";
            cout << endl;
        }
    }
};

int main() {
    OpenHashing ht(7, 1); // Size 7, mode 1 (Linear Probing)
    int keys[] = {50, 700, 67, 85, 92};

    for (int i = 0; i < 5; i++) ht.insert(keys[i]);

    ht.display();
    cout << "Index of 92: " << ht.search(92) << endl; // Outputs 3

    ht.remove(67);
    ht.display();
    return 0;
}
