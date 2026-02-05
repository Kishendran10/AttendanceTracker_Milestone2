// *********************************************************
// Function: updateRow
// Purpose: Update status of a student using StudentID
// Developed by: Kishendran A/L Yogalingam (252UC242M9)
// *********************************************************
void updateRow() {
    if (rowCount == 0) {
        cout << "No records available to update.\n";
        return;
    }

    int rowNum;
    cout << "\nEnter row number to update (1 to " << rowCount << "): ";
    cin >> rowNum;
    cin.ignore();

    if (rowNum < 1 || rowNum > rowCount) {
        cout << "ERROR: Invalid row number.\n";
        return;
    }

    int index = rowNum - 1;
    cout << "\nUpdating Record " << rowNum << ":\n";

    for (int c = 0; c < colCount; c++) {
        string input;
        bool valid = false;

        while (!valid) {
            cout << colName[c] << " (current: " << table[index][c] << "): ";
            getline(cin, input);

            if (input.empty()) {
                cout << "ERROR: Input cannot be empty.\n";
                continue;
            }

            if (colType[c] == "INT") {
                bool isNum = true;
                for (char ch : input) {
                    if (!isdigit(ch)) {
                        isNum = false;
                        break;
                    }
                }
                if (!isNum) {
                    cout << "ERROR: Numbers only allowed.\n";
                    continue;
                }
            }

            if (colType[c] == "TEXT" &&
                colName[c].find("status") != string::npos) {

                string temp = input;
                for (char &ch : temp) ch = tolower(ch);

                if (temp == "in class")
                    input = "In Class";
                else if (temp == "not in class")
                    input = "Not In Class";
                else {
                    cout << "ERROR: Enter 'in class' or 'not in class'.\n";
                    continue;
                }
            }

            valid = true;
        }

        table[index][c] = input;
    }

    cout << "Record updated successfully.\n";
}


// *********************************************************
// Function: deleteRow
// Purpose: Delete a row using StudentID
// Developed by: Kishendran A/L Yogalingam (252UC242M9)
// *********************************************************
void deleteRow() {
    if (rowCount == 0) {
        cout << "No records available to delete.\n";
        return;
    }

    int rowNum;
    cout << "\nEnter row number to delete (1 to " << rowCount << "): ";
    cin >> rowNum;
    cin.ignore();

    if (rowNum < 1 || rowNum > rowCount) {
        cout << "ERROR: Invalid row number.\n";
        return;
    }

    int index = rowNum - 1;

    for (int r = index; r < rowCount - 1; r++) {
        for (int c = 0; c < colCount; c++) {
            table[r][c] = table[r + 1][c];
        }
    }

    rowCount--;
    cout << "Record deleted successfully.\n";
}

