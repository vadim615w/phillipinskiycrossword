#include "Crossword.h"
#include <iostream>
#include <fstream>
#include <string>

using namespace std;

int main()
{
    char inputChoice;

    cout << "Enter 'C' for console input or 'F' for file input: ";
    cin >> inputChoice;

    Crossword aGame;

    if (inputChoice == 'C' || inputChoice == 'c') {
        // Console input
        
    }
    else if (inputChoice == 'F' || inputChoice == 'f') {
        // File input
        std::string aFilename;
        cout << "Enter the filename: ";
        cin >> aFilename;

        bool aResult = aGame.Perform(aFilename);

        if (!aResult) {
            cout << "Error reading from file. Check that file " << aFilename << " exists." << endl;
        }
    }
    else {
        cout << "Invalid choice. Please enter 'C' or 'F'." << endl;
        return 1; // Exit with an error code
    }

    return 0;
}
