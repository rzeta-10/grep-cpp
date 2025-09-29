#include <iostream>
#include <string>
#include <set>

bool match_pattern(const std::string& input_line, const std::string& pattern) {
    if (pattern.length() == 1) {
        return input_line.find(pattern) != std::string::npos;
    }else if(pattern.length() == 2 && pattern == "\\d"){
        for(char i : input_line){
            if (isdigit(i)){
                return true;
            }
        }
        return false;
    }else if(pattern.length() == 2 && pattern == "\\w"){
        for(char i : input_line){
            if(isalnum(i) || i == '_'){
                return true;
            }
        }
        return false;
    }else if(pattern[0] == '[' && pattern[pattern.length() - 1] == ']' && pattern[1] == '^'){
        std::set<char> pattern_set;
        std::set<char> input_line_set;
        std::set<char> set_diff;

        for(char i : pattern){
            if(!isalpha(i)) continue;
            pattern_set.insert(i);
            
        }
        for(char i : input_line){
            input_line_set.insert(i);
            
        }
        std::set_difference(input_line_set.begin(), input_line_set.end(), pattern_set.begin(), pattern_set.end(), std::inserter(set_diff, set_diff.begin()));
        if(set_diff.size()==0){
            return false;
        }else{
            return true;
        }
    }else if(pattern[0] == '[' && pattern[pattern.length() - 1] == ']'){
        for(char i : pattern){
            if(!isalpha(i)) continue;
            for(char j : input_line){
                if(i==j){
                    return true;
                }
            }
        }
        return false;
    }
    else {
        throw std::runtime_error("Unhandled pattern " + pattern);
    }
}

int main(int argc, char* argv[]) {
    // Flush after every std::cout / std::cerr
    std::cout << std::unitbuf;
    std::cerr << std::unitbuf;

    if (argc != 3) {
        std::cerr << "Expected two arguments" << std::endl;
        return 1;
    }

    std::string flag = argv[1];
    std::string pattern = argv[2];

    if (flag != "-E") {
        std::cerr << "Expected first argument to be '-E'" << std::endl;
        return 1;
    }

    // Uncomment this block to pass the first stage
     std::string input_line;
     std::getline(std::cin, input_line);
    
     try {
         if (match_pattern(input_line, pattern)) {
             return 0;
         } else {
             return 1;
         }
     } catch (const std::runtime_error& e) {
         std::cerr << e.what() << std::endl;
         return 1;
    }
}
