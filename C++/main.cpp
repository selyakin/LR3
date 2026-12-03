#include "adt/adt.h"

#include <exception>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>

using namespace std;

static void runDemo(const filesystem::path& outputDirectory) {
    Array<int> items{10, 20};
    items.insert(1, 15);
    items.print();

    SinglyLinkedList<string> singly;
    singly.addFront("first");
    singly.addBack("second");
    singly.print();

    DoublyLinkedList<string> doubly;
    doubly.addBack("red");
    doubly.addFront("blue");
    doubly.print();

    Stack<string> stack;
    stack.push("a");
    stack.push("b");
    cout << "Stack pop: " << stack.pop() << '\n';

    Queue<string> queue;
    queue.push("first");
    queue.push("second");
    cout << "Queue pop: " << queue.pop() << '\n';

    HashTable<string, int> table;
    table.put("score", 12);
    if (const auto* score = table.find("score")) {
        cout << "HashTable score: " << *score << '\n';
    }

    CompleteBinaryTree tree;
    tree.insert(10);
    tree.insert(-20);
    tree.insert(30);
    tree.print();

    filesystem::create_directories(outputDirectory);
    const auto textPath = outputDirectory / "lab3_demo.txt";
    const auto binaryPath = outputDirectory / "lab3_demo.bin";
    {
        ofstream out(textPath);
        items.saveText(out);
        out.close();
        if (!out) throw runtime_error("Cannot close the text file");
    }
    {
        ofstream out(binaryPath, ios::binary);
        items.saveBinary(out);
        out.close();
        if (!out) throw runtime_error("Cannot close the binary file");
    }

    Array<int> fromText;
    ifstream text(textPath);
    fromText.loadText(text);
    cout << "Text reload: ";
    fromText.print();

    Array<int> fromBinary;
    ifstream binary(binaryPath, ios::binary);
    fromBinary.loadBinary(binary);
    cout << "Binary reload: ";
    fromBinary.print();
}

int main(int argc, char* argv[]) {
    try {
        if (argc > 2) throw invalid_argument("Usage: lr3 [output-directory]");
        runDemo(argc == 2 ? argv[1] : "demo-data");
    } catch (const exception& error) {
        cerr << "Error: " << error.what() << '\n';
        return 1;
    }
}

