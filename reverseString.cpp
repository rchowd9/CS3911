#include <iostream>
#include <string>
#include <stdexcept>

// Function to reverse a string
std::string reverseString(const std::string &input) {
    // Input validation: check if string is empty
    if (input.empty()) {
        return ""; // Return empty string if input is empty
    }

    std::string reversed = input; // Copy input
    int left = 0;
    int right = reversed.length() - 1;

    // Swap characters from both ends until middle is reached
    while (left < right) {
        std::swap(reversed[left], reversed[right]);
        left++;
        right--;
    }

    return reversed;
}

int main() {
    std::string str;

    std::cout << "Enter a string: ";
    // Use getline to allow spaces in input
    if (!std::getline(std::cin, str)) {
        std::cerr << "Error reading input.\n";
        return 1;
    }

    std::string result = reverseString(str);
    std::cout << "Reversed string: " << result << "\n";

    return 0;
}
