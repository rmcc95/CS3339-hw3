#include <iostream>
#include <vector>
#include <fstream>
using namespace std;

struct CacheEntry {
    bool valid;//Valid bit
    int tag;
};

class CacheSimulator {
private:
    int numEntries;
    int associativity;
    int numSets;

    //2D cache: sets × entries
    vector<vector<CacheEntry>> cache;

    //to track cache replacement using queue like FIFO
    vector<int> fifoPointer;

public:
    CacheSimulator(int entries, int assoc) {
        numEntries = entries;
        associativity = assoc;
        numSets = numEntries / associativity;

        //initialize cache
        cache.resize(numSets, vector<CacheEntry>(associativity));
        fifoPointer.resize(numSets, 0);

        for (int i = 0; i < numSets; i++) {
            for (int j = 0; j < associativity; j++) {
                cache[i][j].valid = false;
                cache[i][j].tag = -1;
            }
        }
    }

    //gets index
    int getSetIndex(int address) {
        return address % numSets;
    }

    //gets tag
    int getTag(int address) {
        return address / numSets;
    }

    //access cache
    bool access(int address) {
        int setIndex = getSetIndex(address);
        int tag = getTag(address);

        //checks for cache hit
        for (int i = 0; i < associativity; i++) {
            if (cache[setIndex][i].valid && cache[setIndex][i].tag == tag) {
                return true;//Hit
            }
        }

        //miss? find empty slot
        for (int i = 0; i < associativity; i++) {
            if (!cache[setIndex][i].valid) {
                cache[setIndex][i].valid = true;
                cache[setIndex][i].tag = tag;
                return false;//miss
            }
        }

        //miss & full? replace
        int replaceIndex = fifoPointer[setIndex];

        cache[setIndex][replaceIndex].tag = tag;
        cache[setIndex][replaceIndex].valid = true;

        //move FIFO pointer
        fifoPointer[setIndex] = (fifoPointer[setIndex] + 1) % associativity;

        return false; //miss
    }
};

int main(int argc, char* argv[]) {
    if (argc != 4) {
        cout << "Need to input: ./cache_sim, number of entries, associativity, and input_file\n";
        return 1;
    }

    int numEntries = stoi(argv[1]);
    int associativity = stoi(argv[2]);
    string inputFile = argv[3];

    CacheSimulator sim(numEntries, associativity);

    ifstream inFile(inputFile);
    ofstream outFile("cache_sim_output");

    int address;

    while (inFile >> address) {
        bool hit = sim.access(address);

        if (hit)
            outFile << address << " : HIT\n";
        //else if(!hit && )
          //  outFile << address << " : COMPULSORY MISS\n";
        else
        	outFile << address << " : MISS\n";
    }

    inFile.close();
    outFile.close();

    return 0;
}
