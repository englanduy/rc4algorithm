#ifndef RC4_DECRYPT_H
#define RC4_DECRYPT_H

#include "rc4_utils.h"
#include <string>
#include <vector>

using namespace std;

namespace RC4Decrypt {
    // Ham giai ma van ban su dung RC4
    string decrypt(const vector<unsigned char>& ciphertext, const string& key) {
        unsigned char S[256];
        
        // Buoc 1: Khoi tao S-box (KSA)
        RC4Utils::initializeKSA(S, key);
        
        // Buoc 2: Tao keystream (PRGA)
        vector<unsigned char> keystream = RC4Utils::generateKeystream(S, ciphertext.size());
        
        // Buoc 3: XOR ciphertext voi keystream de khoi phuc plaintext
        string plaintext = "";
        for (size_t i = 0; i < ciphertext.size(); i++) {
            plaintext += (char)(ciphertext[i] ^ keystream[i]);
        }
        
        return plaintext;
    }
}

#endif