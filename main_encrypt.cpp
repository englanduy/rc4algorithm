#include <iostream>
#include "rc4_utils.h"
#include "rc4_encrypt.h"

using namespace std;

int main() {
    // Khai bao bien
    string plaintext = "Hanoi University of Science and Technology";
    string key;
    
    // Nhap key tu nguoi dung
    cout << "=== RC4 ENCRYPTION PROGRAM ===" << endl;
    cout << "Plaintext: " << plaintext << endl;
    cout << "Enter encryption key: ";
    getline(cin, key);
    
    // Goi ham ma hoa
    vector<unsigned char> ciphertext = RC4Encrypt::encrypt(plaintext, key);
    
    // Chuyen doi sang dang binary
    string binaryCiphertext = RC4Utils::toBinaryString(ciphertext);
    
    // Hien thi ket qua
    cout << "\n--- ENCRYPTION RESULT ---" << endl;
    cout << "Ciphertext (Binary):\n" << binaryCiphertext << endl;
    
    // Hien thi dang hex de tham khao
    cout << "\nCiphertext (Hex): ";
    for (unsigned char byte : ciphertext) {
        printf("%02X ", byte);
    }
    cout << endl;
    
    return 0;
}