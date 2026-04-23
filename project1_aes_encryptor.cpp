#include <iostream>
#include <fstream>
#include <string>
#include <cstring>
#include <vector>
#include <iomanip>

// Simple XOR-based encryption (for quick implementation)
class SimpleAES {
private:
    unsigned char key[32];
    
public:
    SimpleAES(const std::string& password) {
        // Derive key from password
        for (int i = 0; i < 32; i++) {
            key[i] = password[i % password.length()] ^ (i * 37);
        }
    }
    
    std::vector<unsigned char> encrypt(const std::vector<unsigned char>& data) {
        std::vector<unsigned char> result;
        
        for (size_t i = 0; i < data.size(); i++) {
            // XOR with key (rotating key)
            unsigned char encrypted = data[i] ^ key[i % 32];
            // Add position-based shift for extra security
            encrypted = ((encrypted << 3) | (encrypted >> 5)) ^ (i & 0xFF);
            result.push_back(encrypted);
        }
        
        return result;
    }
    
    std::vector<unsigned char> decrypt(const std::vector<unsigned char>& data) {
        std::vector<unsigned char> result;
        
        for (size_t i = 0; i < data.size(); i++) {
            unsigned char decrypted = data[i] ^ (i & 0xFF);
            decrypted = ((decrypted >> 3) | (decrypted << 5));
            decrypted ^= key[i % 32];
            result.push_back(decrypted);
        }
        
        return result;
    }
};

void printHex(const std::vector<unsigned char>& data) {
    for (unsigned char c : data) {
        std::cout << std::hex << std::setw(2) << std::setfill('0') << (int)c;
    }
    std::cout << std::dec << std::endl;
}

int main(int argc, char* argv[]) {
    if (argc < 4) {
        std::cout << "=== File Encryption Tool ===" << std::endl;
        std::cout << "Usage: " << argv[0] << " <encrypt|decrypt> <inputfile> <outputfile>" << std::endl;
        std::cout << "Example: " << argv[0] << " encrypt secret.txt secret.enc" << std::endl;
        return 1;
    }
    
    std::string command = argv[1];
    std::string inputFile = argv[2];
    std::string outputFile = argv[3];
    
    // Get password
    std::string password;
    std::cout << "Enter password: ";
    std::getline(std::cin, password);
    
    if (password.empty()) {
        std::cerr << "Error: Password cannot be empty" << std::endl;
        return 1;
    }
    
    SimpleAES aes(password);
    
    // Read input file
    std::ifstream inFile(inputFile, std::ios::binary);
    if (!inFile.is_open()) {
        std::cerr << "Error: Cannot open input file" << std::endl;
        return 1;
    }
    
    std::vector<unsigned char> fileData((std::istreambuf_iterator<char>(inFile)),
                                        std::istreambuf_iterator<char>());
    inFile.close();
    
    std::vector<unsigned char> result;
    
    if (command == "encrypt") {
        result = aes.encrypt(fileData);
        std::cout << "✓ Encryption complete!" << std::endl;
    } else if (command == "decrypt") {
        result = aes.decrypt(fileData);
        std::cout << "✓ Decryption complete!" << std::endl;
    } else {
        std::cerr << "Error: Unknown command" << std::endl;
        return 1;
    }
    
    // Write output file
    std::ofstream outFile(outputFile, std::ios::binary);
    if (!outFile.is_open()) {
        std::cerr << "Error: Cannot create output file" << std::endl;
        return 1;
    }
    
    outFile.write((const char*)result.data(), result.size());
    outFile.close();
    
    std::cout << "Input size: " << fileData.size() << " bytes" << std::endl;
    std::cout << "Output size: " << result.size() << " bytes" << std::endl;
    std::cout << "Saved to: " << outputFile << std::endl;
    
    return 0;
}
