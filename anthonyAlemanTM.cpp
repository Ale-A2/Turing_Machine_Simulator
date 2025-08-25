#include <iostream>
#include <vector>
#include <string>
#include <fstream>

const int max_instructions = 1000;

struct instruction {
    char current_state_;
    char cur_tape_symbol_;
    char new_state_;
    char new_symbol_;
    char direction_;
};

class Node {
public:
    char symbol_;
    Node* prev_;
    Node* next_;

    Node(char s = 'B') {
        symbol_ = s;
        prev_ = next_ = nullptr;
    }
};

class Tape {
private:
    Node* current_; // this is the tape head
    instruction transition[max_instructions]; // instruction struct initialized to have a 1000 max instructions
    int transition_count_ = 0;
    char current_state_m;
    char blank = 'B';
    char starting_state_ = '0';
    char final_state_ = 'f';


public:
    // Initialize the tape with input string
    Tape(const std::string& input) {
        Node* head = new Node(blank); // Starting blank node
        current_ = head;

        // Fill the tape with input
        for (char ch : input) {
            current_->next_ = new Node(ch);
            current_->next_->prev_ = current_;
            current_ = current_->next_;
        }

        // Add a blank node at the end
        current_->next_ = new Node(blank);
        current_->next_->prev_ = current_;

        // Move head back to the first character
        while (current_->prev_ -> symbol_ != blank) {
            current_ = current_->prev_;
        }

        // Initialize state
        current_state_m = starting_state_;
    }

    // Move head left and expand tape if needed
    void moveLeft() {
        if (!current_->prev_) { // No left node, so expand left
            current_->prev_ = new Node(blank);
            current_->prev_->next_ = current_;
        }
        current_ = current_->prev_;
    }

    // Move head right and expand tape if needed
    void moveRight() {
        if (!current_->next_) { // No right node, so expand right
            current_->next_ = new Node(blank);
            current_->next_->prev_ = current_;
        }
        current_ = current_->next_;
    }

    // Read and store instructions from a file
    bool readFile(const std::string& file_name) {
        std::ifstream file(file_name);
        if (!file.is_open()) return false;
    
        std::string str;
        int i = 0;
    
        while (std::getline(file, str)) {
            if (str.empty() || str.substr(0, 2) == "//") continue;
    
            instruction inst;
            inst.current_state_ = str[0];
            inst.cur_tape_symbol_ = str[2];
            inst.new_state_ = str[4];
            inst.new_symbol_ = str[6];
            inst.direction_ = str[8];
    
            if (i < max_instructions) {
                transition[i] = inst;
                i++;
                transition_count_++;
            }
        }
    
        file.close();
        return true;
    }

    // Display the current state of the tape
    void display() {
        Node* temp = current_;
    
        // Move to the leftmost node
        while (temp->prev_  != nullptr ) {
            temp = temp->prev_;
        }
    
        // Traverse and print the tape
        while (temp -> next_ != nullptr) {
            if (temp == current_ ) {
                // Display current state before the symbol being looked at
                std::cout << "[" << current_state_m << "]";
            }
            std::cout << temp-> symbol_; // Print the symbol
            temp = temp->next_;
        }
        std::cout << std::endl;
    }

    bool applyTransition() {
        for (int i = 0; i < transition_count_; i++) {
            if (transition[i].current_state_ == current_state_m &&
                transition[i].cur_tape_symbol_ == current_->symbol_) {
    
                // Update state and symbol
                current_state_m = transition[i].new_state_;
                current_->symbol_ = transition[i].new_symbol_;
    
                // Move head AFTER updating the state and symbol
                if (transition[i].direction_ == 'L') {
                    moveLeft();
                } else if (transition[i].direction_ == 'R') {
                    moveRight();
                }
    
                return true; // Transition found and applied
            }
        }
        return false; // No valid transition found
    }
    

    void runTM() {
        display(); // Show initial tape state
        int move_count = 1;
    
        while (current_state_m != final_state_) {
            bool instruction = applyTransition();
            if (instruction == false) { // 
                std::cout << "String was not accepted." << std::endl;
                return;
            }
            display();

            // if ((current_ -> prev_ -> prev_ -> symbol_ == current_ -> symbol_)&& (current_->symbol_ == current_ -> prev_ -> symbol_) && (current_ -> symbol_ == current_-> next_ -> symbol_ ) && (current_ -> symbol_ == current_-> next_ -> next_ ->symbol_ )){
            //     char loop;
            //     std::cout << "\nThe latest IDs share similar character symbols and states, it may be looping, should we stop? (y/n): ";
            //     std::cin >> loop;
            //     if (loop == 'y'){
            //         std::cout << "\nLoop stopped\n";
            //         return;
            //     }
            // }
            if (move_count % 100 == 0) {
                char choice;
                std::cout << "\nSlow Down. You have Reached " << move_count << " moves, The Machine may be looping. Continue? (y/n): ";
                std::cin >> choice;
    
                if (choice == 'n') {
                    std::cout << "\nExecution stopped.\n";
                    return;
                }
            }
            move_count++;
        }
        std::cout << "String accepted!" << std::endl;
    }

    // Destructor to clean up memory
    ~Tape() {
        while (current_->prev_) {
            current_ = current_->prev_;
        }
        while (current_) {
            Node* next = current_->next_;
            delete current_;
            current_ = next;
        }
    }

    //helper to verify contents in intruction struct
    // void printInstructions() {
    //     std::cout << "\n=== Loaded Instructions ===\n";
    //     for (int i = 0; i < transition_count_; i++) {
    //         std::cout << "[" 
    //                   << transition[i].current_state_ << " "
    //                   << transition[i].cur_tape_symbol_ << " "
    //                   << transition[i].new_state_ << " "
    //                   << transition[i].new_symbol_ << " "
    //                   << transition[i].direction_
    //                   << "]" << std::endl;
    //     }
    //     std::cout << "===========================" << std::endl;
    // }
};

// Main function
int main() {
    std::string filename;
    std::cout << "Enter the Turing Machine code file name: ";
    std::cin >> filename;

    Tape* tm = nullptr;

    // Load instructions once at the beginning
    while (true) {
        std::string input;
        std::cout << "\nIt's TURING TIME!! Enter the input string (or 'exit' to quit): ";
        std::cin >> input;

        if (input == "exit") {
            std::cout << "Programa terminado! ORALE" << std::endl;
            break;
        }

        bool valid = true;
        for (char c : input) {
            if (c != '0' && c != '1') {
                valid = false;
                break;
            }
        }

        if (!valid) {
            std::cout << "\nInvalid input! Only '0' and '1' are allowed.\n";
            continue; // Ask for input again
        }

        // Clean up the previous tape if it exists
        if (tm) delete tm;

        tm = new Tape(input);

        if (!tm->readFile(filename)) {
            std::cerr << "Error loading file." << std::endl;
            delete tm;
            return 1;
        }

        // tm -> printInstructions();
        // Run the machine
        tm->runTM();
    }

    if (tm) delete tm; // Clean up before exiting
    return 0;
}