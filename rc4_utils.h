#ifndef RC4_UTILS_H
#define RC4_UTILS_H

#include <string>
#include <vector>

using namespace std;

namespace RC4Utils {
    // Ham khoi tao S-box (Key Scheduling Algorithm - KSA)
    void initializeKSA(unsigned char S[], const string& key) {
        int keyLength = key.length();
        
        // Khoi tao S-box voi gia tri tu 0-255
        for (int i = 0; i < 256; i++) {
            S[i] = i;
        }
        
        // Hoan vi S-box dua tren key
        int j = 0;
        for (int i = 0; i < 256; i++) {
            j = (j + S[i] + key[i % keyLength]) % 256;
            // Swap S[i] va S[j]
            unsigned char temp = S[i];
            S[i] = S[j];
            S[j] = temp;
        }
    }
    
    // Ham tao keystream (Pseudo-Random Generation Algorithm - PRGA)
    vector<unsigned char> generateKeystream(unsigned char S[], int length) {
        vector<unsigned char> keystream(length);
        int i = 0, j = 0;
        
        for (int k = 0; k < length; k++) {
            i = (i + 1) % 256;
            j = (j + S[i]) % 256;
            
            // Swap S[i] va S[j]
            unsigned char temp = S[i];
            S[i] = S[j];
            S[j] = temp;
            
            // Tao byte keystream
            int t = (S[i] + S[j]) % 256;
            keystream[k] = S[t];
        }
        
        return keystream;
    }
    
    // Ham chuyen doi sang dang binary string
    string toBinaryString(const vector<unsigned char>& data) {
        string binary = "";
        for (unsigned char byte : data) {
            for (int i = 7; i >= 0; i--) {
                binary += ((byte >> i) & 1) ? '1' : '0';
            }
            binary += " "; // Them khoang trang giua cac byte
        }
        if (!binary.empty()) {
            binary.pop_back(); // Xoa khoang trang cuoi
        }
        return binary;
    }
}

#endif