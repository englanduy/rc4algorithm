#include <iostream>
#include <sstream>
#include "rc4_utils.h"
#include "rc4_decrypt.h"

using namespace std;

int main() {
    // Khai bao bien
    string key;
    string hexInput;
    vector<unsigned char> ciphertext;
    
    // Nhap key tu nguoi dung
    cout << "=== RC4 DECRYPTION PROGRAM ===" << endl;
    cout << "Enter decryption key: ";
    getline(cin, key);
    
    // Nhap ciphertext dang hex
    cout << "Enter ciphertext (hex format, e.g., A3 B2 C1): ";
    getline(cin, hexInput);
    
    // Chuyen doi hex string thanh bytes
    stringstream ss(hexInput);
    string hexByte;
    while (ss >> hexByte) {
        unsigned char byte = (unsigned char)strtol(hexByte.c_str(), NULL, 16);
        ciphertext.push_back(byte);
    }
    
    // Chuyen ciphertext sang binary de hien thi
    string binaryCiphertext = RC4Utils::toBinaryString(ciphertext);
    
    // Goi ham giai ma
    string plaintext = RC4Decrypt::decrypt(ciphertext, key);
    
    // Hien thi ket qua
    cout << "\n--- DECRYPTION RESULT ---" << endl;
    cout << "Ciphertext (Binary):\n" << binaryCiphertext << endl;
    cout << "\nDecrypted text: " << plaintext << endl;
    
    return 0;
}