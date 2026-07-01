#include <iostream>
#include <string>
using namespace std;

string encrypt(string text, string key) {
    string cipher = "";
    int keyIndex = 0;

    for (int i = 0; i < text.length(); i++) {

        char t = text[i];

        if (isalpha(t)) {

            int p = t - 'A';                    // plaintext letter → number
            int k = key[keyIndex % key.length()] - 'A';  // key letter → number

            int c = (p + k) % 26;               // encryption formula

            cipher += char(c + 'A');            // convert number → letter

            keyIndex++;
        }
    }

    return cipher;
}

string decrypt(string cipher, string key) {
    string text = "";
    int keyIndex = 0;

    for (int i = 0; i < cipher.length(); i++) {

        char c = cipher[i];

        if (isalpha(c)) {

            int ci = c - 'A';                    // ciphertext → number
            int k = key[keyIndex % key.length()] - 'A';

            int p = (ci - k + 26) % 26;          // decryption formula

            text += char(p + 'A');

            keyIndex++;
        }
    }

    return text;
}

int main() {

    string plaintext, key;

    cout << "Enter Plaintext (CAPITAL letters): ";
    cin >> plaintext;

    cout << "Enter Key (CAPITAL letters): ";
    cin >> key;

    string cipher = encrypt(plaintext, key);

    cout << "Cipher Text: " << cipher << endl;

    string decrypted = decrypt(cipher, key);

    cout << "Decrypted Text: " << decrypted << endl;

    return 0;
}