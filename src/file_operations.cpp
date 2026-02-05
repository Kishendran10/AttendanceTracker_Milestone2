then try to push

file_operations.cpp
cpp
#include "headers.h"

bool loadFromCSVFile(const string &filename) {
    cout << "Reading data from file: " << filename << "...\n";

    ifstream file(filename);
    if (!file.is_open()) {
        cout << "File not found: " << filename << endl;
        return false;
    }

    string line, cell;
    rowCount = 0;

    // Read header
    getline(file, line);
    stringstream header(line);
    colCount = 0;

    for (int i = 0; i < MAX_COLS; i++) columnNames[i] = "";

    while (getline(header, cell, ',') && colCount < MAX_COLS) {
        size_t start = cell.find_first_not_of(" \t\"");
        size_t end = cell.find_last_not_of(" \t\"");
        if (start != string::npos && end != string::npos) {
            columnNames[colCount] = cell.substr(start, end - start + 1);
        } else {
            columnNames[colCount] = cell;
        }
        colCount++;
    }

    while (getline(file, line) && rowCount < MAX_ROWS) {
        if (line.empty()) continue;

        stringstream rowStream(line);
        for (int c = 0; c < colCount; c++) {
            if (getline(rowStream, table[rowCount][c], ',')) {
                string &value = table[rowCount][c];
                size_t start = value.find_first_not_of(" \t\"");
                size_t end = value.find_last_not_of(" \t\"");
                if (start != string::npos && end != string::npos) {
                    value = value.substr(start, end - start + 1);
                }
            } else {
                table[rowCount][c] = "";
            }
        }
        rowCount++;
    }

    file.close();
    cout << "Successfully loaded " << rowCount << " records from: " << filename << endl;
    return true;
}

void saveToCSVFile() {
    string filePath = "bin\\Debug\\" + currentFilename;

    ofstream file(filePath);
    if (!file.is_open()) {
        cout << "Error: Could not create file \"" << filePath << "\"\n";
        return;
    }

    // Write header
    for (int c = 0; c < colCount; c++) {
        file << columnNames[c];
        if (c < colCount - 1) file << ",";
    }
    file << endl;

    // Write data
    for (int r = 0; r < rowCount; r++) {
        for (int c = 0; c < colCount; c++) {
            file << table[r][c];
            if (c < colCount - 1) file << ",";
        }
        file << endl;
    }

    file.close();
    cout << "\n✓ Changes saved to: " << filePath << endl;
    cout << "  Total records: " << rowCount << endl;
}
