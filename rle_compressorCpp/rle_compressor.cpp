#include <iostream>
#include <fstream>
#include <string>
#include <cctype>
using namespace std;

class RLECompressor {
public:
    // Compress file
    void compress(const string &inputFile, const string &outputFile) {
        ifstream in(inputFile);
        if (!in) {
            cerr << "❌ Error: Cannot open input file.\n";
            return;
        }

        ofstream out(outputFile, ios::binary);
        if (!out) {
            cerr << "❌ Error: Cannot open output file.\n";
            return;
        }

        char current, prev = '\0';
        int count = 0;
        long originalSize = 0, compressedSize = 0;

        while (in.get(current)) {
            originalSize++;
            if (current == prev) {
                count++;
            } else {
                if (count > 0) {
                    out << count << prev;
                    compressedSize += to_string(count).size() + 1;
                }
                prev = current;
                count = 1;
            }
        }

        if (count > 0) {
            out << count << prev;
            compressedSize += to_string(count).size() + 1;
        }

        in.close();
        out.close();

        cout << "✅ Compression complete.\n";
        cout << "Original size: " << originalSize << " bytes\n";
        cout << "Compressed size: " << compressedSize << " bytes\n";
        cout << "Compression ratio: " 
             << (100.0 * compressedSize / originalSize) << "%\n";
    }

    // Decompress file
    void decompress(const string &inputFile, const string &outputFile) {
        ifstream in(inputFile, ios::binary);
        if (!in) {
            cerr << "❌ Error: Cannot open compressed file.\n";
            return;
        }

        ofstream out(outputFile);
        if (!out) {
            cerr << "❌ Error: Cannot open output file.\n";
            return;
        }

        string countStr;
        char ch;
        while (in.peek() != EOF) {
            if (isdigit(in.peek())) {
                countStr.clear();
                while (isdigit(in.peek())) {
                    countStr.push_back(in.get());
                }
                int count = stoi(countStr);
                ch = in.get();
                for (int i = 0; i < count; i++) out.put(ch);
            }
        }

        in.close();
        out.close();

        cout << "✅ Decompression complete.\n";
    }
};

int main() {
    RLECompressor rle;
    int choice;
    string inputFile, outputFile;

    do {
        cout << "\n===== RLE Compression System =====\n";
        cout << "1. Compress File\n";
        cout << "2. Decompress File\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Enter input text file name: ";
                cin >> inputFile;
                cout << "Enter output compressed file name: ";
                cin >> outputFile;
                rle.compress(inputFile, outputFile);
                break;

            case 2:
                cout << "Enter compressed file name: ";
                cin >> inputFile;
                cout << "Enter output text file name: ";
                cin >> outputFile;
                rle.decompress(inputFile, outputFile);
                break;

            case 0:
                cout << "Exiting... Goodbye!\n";
                break;

            default:
                cout << "❌ Invalid choice. Try again.\n";
        }
    } while (choice != 0);

    return 0;
}