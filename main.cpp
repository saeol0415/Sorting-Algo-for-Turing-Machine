#include <iostream>
#include <vector>
#include <string>

// Assume the tape is an vector of characters
struct Tape {
    std::vector<char> cells;
    int head;          // Current head position
    long transitions;  // Total number of transitions
    long headMoves;    // Total head moves

    Tape(const std::string& input) : cells(input.begin(), input.end()), head(0), transitions(0), headMoves(0) {}

    char read() {
        transitions++;
        return cells[head];
    }

    void write(char c) {
        transitions++;
        cells[head] = c;
    }

    void moveLeft() {
        transitions++;
        head--;
        headMoves++;
    }

    void moveRight() {
        transitions++;
        head++;
        headMoves++;
    }

    void print() const {
        for (char c : cells) {
            std::cout << c;
        }
        std::cout << "\n";
    }
};

void bubbleSortOnTape(Tape& tape, int length) {
    for (int pass = 0; pass < length - 1; pass++) {
        // Move head to the start of the tape
        while (tape.head > 0) tape.moveLeft();

        for (int i = 0; i < length - pass - 1; i++) {
            char a = tape.read();
            tape.moveRight();
            char b = tape.read();
            if (a > b) {
                // Exchange
                tape.moveLeft();
                tape.write(b);
                tape.moveRight();
                tape.write(a);
            }
        }
    }
}

void merge(Tape& tape, int left, int mid, int right, int tempStart) {
    int i = left;
    int j = mid + 1;
    int k = tempStart;

    // Move head to the start of the temporary area
    tape.head = i;

    while (i <= mid && j <= right) {
        // Move to i and read
        while (tape.head != i) tape.head < i ? tape.moveRight() : tape.moveLeft();
        char leftVal = tape.read();

        // Move to j and read
        while (tape.head != j) tape.head < j ? tape.moveRight() : tape.moveLeft();
        char rightVal = tape.read();

        if (leftVal <= rightVal) {
            // Write leftVal to temp
            while (tape.head != k) tape.head < k ? tape.moveRight() : tape.moveLeft();
            tape.write(leftVal);
            i++;
        } else {
            // Write rightVal to temp
            while (tape.head != k) tape.head < k ? tape.moveRight() : tape.moveLeft();
            tape.write(rightVal);
            j++;
        }
        k++;
    }

    // Remaining left part
    while (i <= mid) {
        while (tape.head != i) tape.head < i ? tape.moveRight() : tape.moveLeft();
        char val = tape.read();
        while (tape.head != k) tape.head < k ? tape.moveRight() : tape.moveLeft();
        tape.write(val);
        i++;
        k++;
    }

    // Remaining right part
    while (j <= right) {
        while (tape.head != j) tape.head < j ? tape.moveRight() : tape.moveLeft();
        char val = tape.read();
        while (tape.head != k) tape.head < k ? tape.moveRight() : tape.moveLeft();
        tape.write(val);
        j++;
        k++;
    }

    // Copy back to original tape
    for (int t = 0; t < right - left + 1; t++) {
        while (tape.head != tempStart + t) tape.head < tempStart + t ? tape.moveRight() : tape.moveLeft();
        char val = tape.read();
        while (tape.head != left + t) tape.head < left + t ? tape.moveRight() : tape.moveLeft();
        tape.write(val);
    }
}

void mergeSortOnTape(Tape& tape, int length) {
    int tempStart = length; // Start index for temporary storage
    tape.cells.resize(length * 2); // Resize tape to accommodate temporary storage

    for (int size = 1; size < length; size *= 2) {
        for (int left = 0; left < length - size; left += 2 * size) {
            int mid = left + size - 1;
            int right = std::min(left + 2 * size - 1, length - 1);
            merge(tape, left, mid, right, tempStart);
        }
    }
    tape.cells.resize(length); // Resize back to original length
}

int main() {
    std::string input = "53142";
    Tape tape(input);
    tape.print();
    mergeSortOnTape(tape, 5);
    tape.print();
    std::cout << "Total transitions: " << tape.transitions << "\n";
    std::cout << "Total head moves: " << tape.headMoves << "\n";
    return 0;
}
