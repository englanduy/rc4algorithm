#ifndef RC4_ENCRYPT_H
#define RC4_ENCRYPT_H

#include "rc4_utils.h"
#include <string>
#include <vector>

using namespace std;

namespace RC4Encrypt {
    // Ham ma hoa van ban su dung RC4
    vector<unsigned char> encrypt(const string& plaintext, const string& key) {
        unsigned char S[256];
        
        // Buoc 1: Khoi tao S-box (KSA)
        RC4Utils::initializeKSA(S, key);
        
        // Buoc 2: Tao keystream (PRGA)
        vector<unsigned char> keystream = RC4Utils::generateKeystream(S, plaintext.length());
        
        // Buoc 3: XOR plaintext voi keystream de tao ciphertext
        vector<unsigned char> ciphertext(plaintext.length());
        for (size_t i = 0; i < plaintext.length(); i++) {
            ciphertext[i] = plaintext[i] ^ keystream[i];
        }
        
        return ciphertext;
    }
}

#endif