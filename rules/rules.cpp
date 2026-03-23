#include "rules.h"
#include <cctype>
#include <set>

using namespace std;

vector<string> generate_variations(const string& base_word) {
    if (base_word.empty()) return {};
    
    set<string> variations;
    variations.insert(base_word);
    
    // Capitalization
    string first_cap = base_word;
    first_cap[0] = toupper(first_cap[0]);
    variations.insert(first_cap);
    
    string all_caps = base_word;
    for (char& c : all_caps) c = toupper(c);
    variations.insert(all_caps);
    
    string toggle_case = base_word;
    for (size_t i = 0; i < toggle_case.length(); ++i) {
        if (i % 2 == 0) toggle_case[i] = toupper(toggle_case[i]);
        else toggle_case[i] = tolower(toggle_case[i]);
    }
    variations.insert(toggle_case);

    // L33t Speak
    auto apply_l33t = [](const string& word) {
        string w = word;
        for (char& c : w) {
            char l = tolower(c);
            if (l == 'a') c = '@';
            else if (l == 'e') c = '3';
            else if (l == 'i') c = '1';
            else if (l == 'o') c = '0';
            else if (l == 's') c = '$';
        }
        return w;
    };
    
    variations.insert(apply_l33t(base_word));
    variations.insert(apply_l33t(first_cap));
    
    // Suffixes
    vector<string> suffixes = {"123", "1234", "1", "2024", "2024!", "!", "!!"};
    
    vector<string> current_vars(variations.begin(), variations.end());
    for (const string& v : current_vars) {
        for (const string& s : suffixes) {
            variations.insert(v + s);
        }
    }
    
    return vector<string>(variations.begin(), variations.end());
}
