#include <iostream>
#include <fstream>
#include <string>
#include <random>
#include <iomanip>

struct Record {
    int id;
    double value;
    char code;
    bool active;
};

void generateRandomRecord(Record& rec, int index) {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> idDist(1, 1000);
    std::uniform_real_distribution<> valDist(0.0, 1000.0);
    std::uniform_int_distribution<> codeDist(65, 90);
    std::uniform_int_distribution<> boolDist(0, 1);

    rec.id = index;
    rec.value = valDist(gen);
    rec.code = static_cast<char>(codeDist(gen));
    rec.active = boolDist(gen) == 1;
}

void writeRecordsToFile(const std::string& filename) {
    std::ofstream file(filename, std::ios::binary);
    if (!file) {
        std::cerr << "Error opening file for writing!" << std::endl;
        return;
    }

    for (int i = 1; i <= 10; ++i) {
        Record rec;
        generateRandomRecord(rec, i);
        file.write(reinterpret_cast<const char*>(&rec), sizeof(Record));
    }

    file.close();
}

void readAndDisplayRecords(const std::string& filename) {
    std::ifstream file(filename, std::ios::binary);
    if (!file) {
        std::cerr << "Error opening file for reading!" << std::endl;
        return;
    }

    Record rec;
    std::cout << "\n" << std::string(50, '=') << std::endl;
    std::cout << std::left << std::setw(10) << "ID"
        << std::setw(15) << "Value"
        << std::setw(10) << "Code"
        << std::setw(10) << "Active" << std::endl;
    std::cout << std::string(50, '-') << std::endl;

    while (file.read(reinterpret_cast<char*>(&rec), sizeof(Record))) {
        std::cout << std::left << std::setw(10) << rec.id
            << std::setw(15) << std::fixed << std::setprecision(2) << rec.value
            << std::setw(10) << rec.code
            << std::setw(10) << (rec.active ? "Yes" : "No") << std::endl;
    }

    std::cout << std::string(50, '=') << std::endl;
    file.close();
}

void getFileSize(const std::string& filename) {
    std::ifstream file(filename, std::ios::binary | std::ios::ate);
    if (file) {
        std::streamsize size = file.tellg();
        std::cout << "\nFile size: " << size << " bytes" << std::endl;
        file.close();
    }
    else {
        std::cerr << "Error getting file size!" << std::endl;
    }
}

int main() {
    std::string filename = "records.bin";

    std::cout << "Writing 10 records to binary file..." << std::endl;
    writeRecordsToFile(filename);

    std::cout << "\nReading and displaying all records:" << std::endl;
    readAndDisplayRecords(filename);

    getFileSize(filename);

    return 0;
}