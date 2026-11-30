#include<iostream>
using namespace std;

struct HNode{
    int key;
    HNode* next;
    HNode(int k) : key(k), next(NULL){}
};

class ChainHash{
    int size;
    HNode** table;
    int HashFunc(int key){return key % size;}
    public:
    ChainHash(int s){
        size = s;
        table = new HNode*[size];
        for(int i = 0; i < size; i++){
            table[i] = NULL;
        }
    }
    ~ChainHash(){
        for(int i = 0; i < size; i++){
            HNode* curr = table[i];
            while(curr){
                HNode* temp = curr;
                curr = curr->next;
                delete temp;
            }
        }
        delete[] table; 
    }
    void insert(int key){
        HNode* n = new HNode(key);
        int idx = HashFunc(key);
        n->next = table[idx];
        table[idx] = n;
    }  
    bool search(int key){
        HNode* curr = table[HashFunc(key)];
        while(curr){
            if(curr->key == key) return true;
            curr = curr->next;
        }
        return false;
    }
    void remove(int key){
        int idx = HashFunc(key);
        HNode* curr = table[idx];
        HNode* prev = NULL;
        while(curr && curr->key != key){
            prev = curr;
            curr = curr->next;
        }
        if(!curr){
            cout << key << " not found." << endl;
            return;
        }
        if(prev){
            prev->next = curr->next;
        }
        else{
            table[idx] = curr->next;
        }
        delete curr;
    }
    void display(){
        for(int i = 0; i < size; i++){
            HNode* curr = table[i];
            cout << "[" << i+1 << "] ";
            while(curr){
                cout << curr->key << "->";
                curr = curr->next;
            }
            cout << "NULL" << endl;
        }
    }
};

int main() {
    ChainHash ht(7);
    int keys[] = {50, 700, 76, 85, 92, 73, 101};
    for (int i = 0; i < 7; i++) ht.insert(keys[i]);
    ht.display();
    cout << ht.search(92) << endl; // 1
    ht.remove(85);
    ht.display();
    return 0;
}
