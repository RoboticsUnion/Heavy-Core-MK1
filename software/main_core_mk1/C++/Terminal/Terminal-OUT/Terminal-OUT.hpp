#pragma once
#include <string>
#include <vector>

class TerminalOUT {
public:
    void terminal_custom_output(std::string content, std::string color);//returns the custom output for the terminal, which is the content passed to the function with the color passed to the function
    void terminal_standard_output();//returns the standard output for the terminal, which is "--> "
    std::string terminal_error_output(std::string error_reason); //returns the error output for the terminal, which is the error message corresponding to the error reason passed to the function
    std::vector<std::string> load_error_message(const std::string config_file_name); // loads the error messages from the file "error_list.txt" and returns them as a vector of strings
    std::string terminal_warning_output(std::string warning_reason); //returns the warning message corresponding to the warning reason from "warning_list.txt"
    std::vector<std::string> load_warning_message(const std::string config_file_name); // loads the warning messages from the file "warning_list.txt"
    void print_error(const std::string& key, const std::string& detail = "", bool write_log = true); // prints the error in red, logs it and waits for Enter
    void print_warning(const std::string& key, const std::string& detail = "", bool write_log = true); // prints the warning in yellow, logs it and waits for Enter
    void wait_for_enter(); // stops the program until Enter is pressed

private:
    const std::string standard_output = "--> "; //standard output variable
    static std::vector<std::string> errors; // error vector
    static std::vector<std::string> warnings; // warning vector
};

extern TerminalOUT terminal_out; // makes the object available to the whole program
