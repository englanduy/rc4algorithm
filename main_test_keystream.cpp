#include <iostream>
#include <fstream>      // De ghi file
#include <vector>
#include "rc4_utils.h"  // Su dung lai ham cua ban

using namespace std;

int main() {
    // 1. Dinh nghia mot key bat ky de kiem tra
    string key = "my-secret-test-key-123";

    // 2. Dinh nghia so luong byte ngau nhien can tao
    // Dieharder can rat nhieu du lieu. 10MB (10,000,000 bytes) la muc toi thieu tot.
    // Ban co the tang len 100MB (100000000) de kiem tra ky hon.
    long length = 10000000; 

    cout << "Generating " << length << " bytes of RC4 keystream..." << endl;

    // 3. Khoi tao S-box (giong nhu ban da lam)
    unsigned char S[256];
    RC4Utils::initializeKSA(S, key);

    // 4. Tao ra dong keystream
    vector<unsigned char> keystream = RC4Utils::generateKeystream(S, length);

    // 5. Ghi dong keystream nay ra file NHI PHAN THO (raw binary)
    // Day la buoc quan trong nhat
    ofstream fout;
    fout.open("rc4_keystream.bin", ios::binary | ios::out);

    if (!fout.is_open()) {
        cerr << "Error: Could not open file for writing!" << endl;
        return 1;
    }

    // Ghi toan bo du lieu tu vector vao file
    fout.write((char*)keystream.data(), keystream.size());
    fout.close();

    cout << "Successfully generated file: rc4_keystream.bin" << endl;
    
    return 0;
}