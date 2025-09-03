#include <iostream>
#include <limits>
#include "MyString.h"

void ShowMenu() 
{
    std::cout << "\n=====================MENU=====================\n";
    std::cout << "1.\tGet string length\n";
    std::cout << "2.\tTrim characters from string\n";
    std::cout << "3.\tConvert to uppercase\n";
    std::cout << "4.\tConvert to lowercase\n";
    std::cout << "5.\tReverse the string\n";
    std::cout << "6.\tGet substring from index to end\n";
    std::cout << "7.\tGet substring from index with length\n";
    std::cout << "8.\tConcatenate with another string\n";
    std::cout << "9.\tFind first index of character\n";
    std::cout << "10.\tFind last index of character\n";
    std::cout << "0.\tExit\n";
}

void InputString(MyString& str) 
{
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cout << "Enter string: ";
    std::cin >> str;
}

int main() 
{
    MyString str;
    int choice;

    do 
    {
        ShowMenu();

        std::cout << "\nChoose an option: ";
        std::cin >> choice;

        switch (choice) 
        {
        case 1:
        {
            InputString(str);
            std::cout << "Length: " << str.GetLength() << "\n";
            break;
        }
        case 2:
        {
            InputString(str);
            str = str.Trim();
            std::cout << "After Trim: " << str << "\n";
            break;
        }
        case 3:
        {
            InputString(str);
            str = str.ToUpperCase();
            std::cout << "Uppercase: " << str << "\n";
            break;
        }
        case 4:
        {
            InputString(str);
            str = str.ToLowerCase();
            std::cout << "Lowercase: " << str << "\n";
            break;
        }
        case 5:
        {
            InputString(str);
            str = str.Reverse();
            std::cout << "Reversed: " << str << "\n";
            break;
        }
        case 6:
        {
            InputString(str);
            int start;
            std::cout << "Start index: ";
            std::cin >> start;
            std::cout << "Substring (to end): " << str.GetSubStr(start) << "\n";
            break;
        }
        case 7:
        {
            InputString(str);
            int start, len;
            std::cout << "Start index: ";
            std::cin >> start;
            std::cout << "Length: ";
            std::cin >> len;
            std::cout << "Substring (range): " << str.GetSubStr(start, len) << "\n";
            break;
        }
        case 8:
        {
            InputString(str);
            MyString other;
            std::cout << "Enter another string to concatenate: ";
            std::cin >> other;
            str += other;
            std::cout << "Concatenated: " << str << "\n";
            break;
        }
        case 9:
        {
            InputString(str);
            char ch;
            std::cout << "Enter character to find: ";
            std::cin >> ch;
            std::cout << "First index: " << str.FirstIndexOf(ch) << "\n";
            break;
        }
        case 10:
        {
            InputString(str);
            char ch;
            std::cout << "Enter character to find: ";
            std::cin >> ch;
            std::cout << "Last index: " << str.LastIndexOf(ch) << "\n";
            break;
        }
        case 0:
        {
            std::cout << "Exiting program...\n";
            break;
        }
        default:
            std::cout << "Invalid option!\n";
            break;
        }

    } while (choice != 0);

    return 0;
}